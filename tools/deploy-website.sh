#!/usr/bin/env bash
# Publish the browser port to the Nginx webserver in one command.
#
#   tools/deploy-website.sh            build, stage, upload and verify
#   tools/deploy-website.sh --dry-run  show what would change on the server
#
# Settings (environment, or ~/.config/kao-the-kangaroo/deploy.env):
#   KAO_DEPLOY_HOST  SSH target, e.g. Debian or rick@SERVER ("local" = a local folder, for tests)
#   KAO_DEPLOY_PATH  web folder on the server
#   KAO_DEPLOY_URL   public address checked after the upload ("" skips the check)
#
# The build output (dist/, relative base) is copied into a stage that only
# rewrites files whose content changed, so unchanged files keep their
# timestamps and rsync's quick check skips them. The upload mirrors the stage
# over SSH: changed files only, all put in place at the end (--delay-updates),
# and files that no longer exist removed afterwards. Nginx keeps running; the
# hashed bundle names in index.html make browsers load the new files.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
config="${XDG_CONFIG_HOME:-$HOME/.config}/kao-the-kangaroo/deploy.env"
[ -f "$config" ] && . "$config"
host="${KAO_DEPLOY_HOST:-Debian}"
dest="${KAO_DEPLOY_PATH:-/var/www/games.nostalgiarealm.com/kao}"
url="${KAO_DEPLOY_URL-https://games.nostalgiarealm.com/kao/classic/}"   # /kao/ is the recompiled port since 2026-12-09 (docs/nginx-kao.conf)
stage="$root/.local/web-deploy/kao"
dry=
case "${1:-}" in
  -n|--dry-run) dry=--dry-run ;;
  "") ;;
  *) echo "Usage: $0 [--dry-run]" >&2; exit 2 ;;
esac

# Never mirror into a guessed folder: the destination must be the absolute
# kao folder (or end in it, for a local test copy).
dest="${dest%/}"
case "$dest" in
  /*/kao) ;;
  *) echo "Refusing to deploy to '$dest': expected an absolute path ending in /kao" >&2; exit 1 ;;
esac

cd "$root"
for file in node_modules/three/package.json node_modules/vite/package.json \
            public/assets/manifest.json public/assets/progression.json; do
  [ -f "$file" ] || { echo "Missing $file; run npm install and npm run prepare:assets (see README)" >&2; exit 1; }
done

echo "== Building"
npm run --silent build

echo "== Staging the web files in $stage"
mkdir -p "$stage"
rsync -rlc --delete dist/ "$stage/"
bundle=$(grep -oE 'assets/index-[A-Za-z0-9_-]+\.js' "$stage/index.html" | head -1)
[ -n "$bundle" ] && [ -s "$stage/$bundle" ] && [ -s "$stage/assets/manifest.json" ] || { echo "Staging incomplete" >&2; exit 1; }
du -sh "$stage" | cut -f1 | sed 's/^/   size: /'

if [ "$host" = local ]; then target="$dest/"; mkdir -p "$dest"
else target="$host:$dest/"; fi
echo "== Uploading to $target${dry:+ (dry run)}"
rsync -rlptz --no-owner --no-group --delete-delay --delay-updates --chmod=D755,F644 --info=stats1 --itemize-changes \
  ${dry:+"$dry"} "$stage/" "$target"

if [ -n "$dry" ] || [ -z "$url" ] || [ "$host" = local ]; then exit 0; fi
echo "== Checking $url"
want=$(sha256sum < "$stage/index.html" | cut -d' ' -f1)
live=$(curl -fsSL --max-time 20 "$url" | sha256sum | cut -d' ' -f1) || live=unreachable
if [ "$live" != "$want" ]; then
  echo "   Warning: the live index.html differs from the upload ($live); check the Nginx root or a cache." >&2; exit 1
fi
echo "   The live site serves the new index.html."
type=$(curl -fsSI --max-time 20 "${url%/}/$bundle" | tr -d '\r' | awk 'tolower($1)=="content-type:"{print $2}') || type=unreachable
case "$type" in
  *javascript*) echo "   $bundle is served as $type." ;;
  *) echo "   Warning: $bundle answered with Content-Type '$type'; Nginx must serve .js as JavaScript." >&2; exit 1 ;;
esac
