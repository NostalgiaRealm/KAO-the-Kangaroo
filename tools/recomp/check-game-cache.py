#!/usr/bin/env python3
"""Check one HTTPS game asset and a missing sibling against an exported file."""

import argparse
from datetime import datetime, timezone
import gzip
from hashlib import sha256
from http.client import HTTPSConnection, HTTPException
from io import BytesIO
import json
from pathlib import Path
import ssl
import sys
from urllib.parse import urlsplit
import zlib


LIMIT = 64 * 1024 * 1024
HEADERS = (
    "Cache-Control", "Expires", "Content-Encoding", "Content-Range", "Content-Length",
    "Content-Type", "Accept-Ranges", "Vary", "ETag", "Last-Modified", "Age",
    "Cross-Origin-Opener-Policy", "Cross-Origin-Embedder-Policy", "Cross-Origin-Resource-Policy",
)


def require(ok, message):
    if not ok:
        raise ValueError(message)


def read_limited(stream):
    data = stream.read(LIMIT + 1)
    require(len(data) <= LIMIT, "File or response exceeds 64 MiB")
    return data


def asset_url(url):
    parts = urlsplit(url)
    require(parts.scheme == "https" and parts.hostname and parts.path.startswith("/"),
            "Provide an absolute HTTPS asset URL")
    require(parts.username is None and "?" not in url and "#" not in url,
            "Use public asset URLs without credentials, queries or fragments")
    return parts


def check(args, report):
    asset = asset_url(args.asset)
    missing = asset_url(args.missing)
    require((asset.hostname, asset.port or 443) == (missing.hostname, missing.port or 443),
            "Use the same HTTPS origin for both URLs")
    require(asset.path != missing.path, "Provide a distinct missing path")
    with args.file.open("rb") as source:
        original = read_limited(source)
    size = len(original)
    require(size >= 2, "Select a file of at least two bytes for a nonzero range")
    report.update(file_bytes=size, file_sha256=sha256(original).hexdigest())
    context = ssl.create_default_context(cafile=args.ca_file)

    def get(url, accept, interval=None):
        entry = dict(url=url.geturl(), accept_encoding=accept, range=interval)
        report["requests"].append(entry)
        request = {"Accept-Encoding": accept}
        if interval:
            request["Range"] = interval
        conn = HTTPSConnection(url.hostname, url.port, timeout=20, context=context)
        try:
            conn.request("GET", url.path, headers=request)
            with conn.getresponse() as response:
                status, headers = response.status, response.headers
                entry.update(status=status, headers={k: headers.get_all(k) for k in HEADERS if k in headers})
                raw = read_limited(response)
        finally:
            conn.close()

        entry.update(body_bytes=len(raw), body_sha256=sha256(raw).hexdigest())
        if "Content-Length" in headers:
            require(int(headers["Content-Length"]) == len(raw), "Content-Length differs from body")
        coding = ",".join(headers.get_all("Content-Encoding", ["identity"])).strip().lower()
        require(coding == "identity" or coding == accept == "gzip", "Unexpected encoding " + coding)
        decoded = raw
        if coding == "gzip":
            require(raw.startswith(b"\x1f\x8b"), "Body labelled gzip lacks gzip signature")
            with gzip.GzipFile(fileobj=BytesIO(raw)) as stream:
                decoded = read_limited(stream)
        entry.update(decoded_bytes=len(decoded), decoded_sha256=sha256(decoded).hexdigest())
        if status in (404, 416):
            controls = [v.strip().lower() for v in headers.get_all("Cache-Control", [])]
            require(controls == ["no-store"], "Expected exactly one Cache-Control: no-store")
            require("Expires" not in headers, "Unexpected Expires on error")
        return status, headers, decoded, len(raw), coding

    def partial(start, end, headers, data):
        expected = f"bytes {start}-{end}/{size}"
        require(headers.get_all("Content-Range") == [expected], "Expected Content-Range: " + expected)
        require(data == original[start:end + 1], "Range bytes differ from release")

    for accept in ("identity", "gzip"):
        status, _, data, length, coding = get(asset, accept)
        require(status == 200 and data == original, "Expected HTTP 200 matching release bytes")
        if coding == "identity":
            start, end = min(19, size - 1), min(514, size - 1)
            status, headers, data, _, _ = get(asset, accept, f"bytes={start}-{end}")
            require(status == 206, "Expected HTTP 206 for nonzero range")
            partial(start, end, headers, data)

        require(get(missing, accept)[0] == 404, "Expected HTTP 404 for absent asset")
        status, headers, data, _, actual = get(asset, accept, f"bytes={length}-")
        if coding == "gzip" and status == 200:
            require(actual == "gzip" and data == original and "Content-Range" not in headers,
                    "Expected the complete gzip response for an ignored range")
            report["gzip_range"] = "Full gzip 200, no gzip 416 observed"
            continue

        # A server may switch from dynamic compression to identity for range reads.
        if coding == "gzip" and status == 206 and actual == "identity" and length < size:
            partial(length, size - 1, headers, data)
            length = size
            report["gzip_range"] = "Identity 206, repeated at identity EOF"
            status, headers, data, _, actual = get(asset, accept, f"bytes={size}-")
        require(status == 416, "Expected HTTP 416 at EOF")
        allowed = {f"bytes */{length}"}
        if coding == "gzip" and length > size:
            allowed.add(f"bytes */{size}")
        ranges = headers.get_all("Content-Range", [])
        require(len(ranges) == 1 and ranges[0] in allowed, "Incorrect HTTP 416 Content-Range total")


def main():
    parser = argparse.ArgumentParser(description=__doc__, epilog=(
        "Use same-origin static URLs without credentials, queries or fragments. No redirects. "
        "64 MiB maximum per file and response, both encoded and decoded. "
        "Review successful cache policies and expected gzip use separately."))
    parser.add_argument("--asset", required=True, help="Public URL of the asset to check")
    parser.add_argument("--missing", required=True, help="Absent URL matching the same routing rule")
    parser.add_argument("--file", type=Path, required=True, help="Uncompressed release file")
    parser.add_argument("--ca-file", help="Trusted CA bundle for staging")
    args = parser.parse_args()
    report = dict(utc=datetime.now(timezone.utc).isoformat(), requests=[], ok=False)
    try:
        check(args, report)
        report["ok"] = True
    except (OSError, EOFError, ValueError, HTTPException, zlib.error) as error:
        report["error"] = str(error)
    print(json.dumps(report, indent=2))
    return 0 if report["ok"] else 1


if __name__ == "__main__":
    sys.exit(main())
