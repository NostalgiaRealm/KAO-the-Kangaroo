#!/usr/bin/env bash
# Publish release/<version>/ to GitHub and GitLab: docs/releasing.md.
#
#   tools/publish-release.sh VERSION [--not-latest] [--without-mac]
#
# Needs the tag pushed to both hosts. Writes SHA256SUMS.txt, creates the GitHub release with every
# file, uploads the files to GitLab's generic package registry, links them from a GitLab release,
# and uses docs/releases/VERSION.md as notes on both, links made absolute.
set -euo pipefail

version="${1:?version, e.g. 1.0.1}"
latest=true
mac=true
for a in "${@:2}"; do
  case "$a" in --not-latest) latest=false ;; --without-mac) mac=false ;; *) echo "Unknown option $a" >&2; exit 1 ;; esac
done
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
dir="$root/release/$version"
notes="$root/docs/releases/$version.md"
gh_repo=NostalgiaRealm/KAO-the-Kangaroo
gl_path=Nostalgia_Realm/KAO-the-Kangaroo
package=kao-the-kangaroo
[ -d "$dir" ] && [ -f "$notes" ] || { echo "Missing $dir or $notes" >&2; exit 1; }
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

cd "$dir"
# the release's own files: not electron-builder's .blockmap and .yml files or the unpacked apps beside them
mapfile -t files < <(find . -maxdepth 1 -type f \( -name 'KAO-the-Kangaroo-*' -o -name 'CHANGELOG-*.md' -o -name 'BUILD-INFO-*.json' \
  -o -name 'integrity-*.json' \) ! -name '*.blockmap' -printf '%f\n' | LC_ALL=C sort)
wants=(web.zip source.tar.gz linux-x86_64.AppImage linux-x64.tar.gz win-x64.exe win-x64.zip)
if $mac; then wants+=(mac-x64.dmg mac-x64.zip mac-arm64.dmg mac-arm64.zip); fi
for want in "${wants[@]}"; do
  [ -f "KAO-the-Kangaroo-$version-$want" ] || { echo "Missing KAO-the-Kangaroo-$version-$want" >&2; exit 1; }
done
sha256sum "${files[@]}" > SHA256SUMS.txt
files+=(SHA256SUMS.txt)
echo "$version: $(wc -l < SHA256SUMS.txt) files"

python3 -I - "$notes" "$work" "$version" "$gh_repo" "$gl_path" <<'PY'
import re, sys
src, work, v, gh, gl = sys.argv[1:6]
s = open(src).read()
hosts = {
    'gh': ('https://github.com/%s/blob/v%s/' % (gh, v), None),
    'gl': ('https://gitlab.com/%s/-/blob/v%s/' % (gl, v),
           ('https://github.com/%s/releases/tag/' % gh, 'https://gitlab.com/%s/-/releases/' % gl)),
}
for host, (base, swap) in hosts.items():
    t = s.replace('](../../CHANGELOG.md)', '](%sCHANGELOG.md)' % base)
    t = t.replace('](../../README.md)', '](%sREADME.md)' % base)
    t = re.sub(r'\]\(\.\./\.\./([^)\s]+)\)', lambda m: '](%s%s)' % (base, m.group(1)), t)
    t = re.sub(r'\]\(\.\./([a-z-]+\.md(?:#[^)\s]*)?)\)', lambda m: '](%sdocs/%s)' % (base, m.group(1)), t)
    t = re.sub(r'\]\(([0-9.]+\.md)\)', lambda m: '](%sdocs/releases/%s)' % (base, m.group(1)), t)
    if swap:
        t = t.replace(*swap)
    assert '](../' not in t
    open('%s/notes-%s.md' % (work, host), 'w').write(t)
PY

if gh release view "v$version" --repo "$gh_repo" >/dev/null 2>&1; then
  gh release upload "v$version" "${files[@]}" --repo "$gh_repo" --clobber
  gh release edit "v$version" --repo "$gh_repo" --draft=false --latest="$latest" \
    --title "KAO the Kangaroo v$version" --notes-file "$work/notes-gh.md" >/dev/null
else
  gh release create "v$version" "${files[@]}" --repo "$gh_repo" --verify-tag --latest="$latest" \
    --title "KAO the Kangaroo v$version" --notes-file "$work/notes-gh.md" >/dev/null
fi
echo "GitHub release v$version published"

token=$(glab config get token --host gitlab.com 2>/dev/null || "$HOME/.local/bin/glab" config get token --host gitlab.com)
project=$(curl -fsS -H "PRIVATE-TOKEN: $token" "https://gitlab.com/api/v4/projects/${gl_path/\//%2F}" | python3 -I -c 'import json,sys; print(json.load(sys.stdin)["id"])')
api="https://gitlab.com/api/v4/projects/$project"
for f in "${files[@]}"; do
  code=$(curl -sS -o /dev/null -w '%{http_code}' -H "PRIVATE-TOKEN: $token" --upload-file "$f" "$api/packages/generic/$package/v$version/$f")
  [ "$code" = 201 ] || { echo "GitLab upload $f: $code" >&2; exit 1; }
done
python3 -I - "$work/notes-gl.md" "$version" "$project" "$package" > "$work/release.json" <<'PY'
import json, sys
notes, v, project, package = sys.argv[1:5]
base = 'https://gitlab.com/api/v4/projects/%s/packages/generic/%s/v%s/' % (project, package, v)
files = [l.split(None, 1)[1].strip() for l in open('SHA256SUMS.txt')] + ['SHA256SUMS.txt']
print(json.dumps({'name': 'KAO the Kangaroo v' + v, 'tag_name': 'v' + v, 'description': open(notes).read(),
                  'assets': {'links': [{'name': f, 'url': base + f, 'direct_asset_path': '/' + f, 'link_type': 'other'} for f in files]}}))
PY
curl -sS -H "PRIVATE-TOKEN: $token" -H 'Content-Type: application/json' -X POST --data @"$work/release.json" "$api/releases" \
  | python3 -I -c "import json,sys; d=json.load(sys.stdin); print('GitLab', d.get('message') or (d['tag_name'], d['commit']['id'][:12], len(d['assets']['links'])))"
