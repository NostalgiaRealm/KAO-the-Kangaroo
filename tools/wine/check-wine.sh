#!/usr/bin/env bash
# The Windows downloads under Wine (the shared rule wine-startup.md): the installer and the portable zip side by side,
# each in a fresh prefix on a virtual display of its own. Hands-off desktop screenshots with their time after launch: two
# cold starts (the second with an empty profile of its own), then two restarts with a save. Between them
# tools/desktop-check.mjs plays level 1 with real keys and sound (play) and checks save, language and the game's Exit
# (verify).
#   tools/wine/check-wine.sh RELEASE_DIR OUT_DIR [VERSION] [setup|zip]
# Needs wine, Xvfb, ImageMagick's import, node with this repository's node_modules. Wine is not Windows.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
rel=$(realpath "$1"); out=$(realpath -m "$2"); ver=${3:-$(node -p "require('$root/package.json').version")}; only=${4:-}
mkdir -p "$out"
setup="$rel/KAO-the-Kangaroo-$ver-win-x64.exe"; zip="$rel/KAO-the-Kangaroo-$ver-win-x64.zip"
# In a distrobox `wine` can be a wrapper that runs the host's without the caller's environment: then the prefix and the
# display go through distrobox-host-exec explicitly.
host=()
if command -v distrobox-host-exec >/dev/null && grep -qs distrobox-host-exec "$(command -v wine)"; then host=(distrobox-host-exec); fi

one() { # tag display port
  local tag=$1 disp=$2 port=$3 p="$out/prefix-$1" log="$out/$1.log" exe="" t
  Xvfb "$disp" -screen 0 1280x900x24 -nolisten tcp >/dev/null 2>&1 & local xvfb=$!
  trap 'kill '"$xvfb"' 2>/dev/null || true' EXIT
  : > "$log"; say() { echo "[$tag] $*" | tee -a "$log"; }
  W() { "${host[@]}" env DISPLAY="$disp" WINEPREFIX="$p" WINEDEBUG=-all PATH=/usr/local/bin:/usr/bin:/bin "$@"; }
  stop() { W wineserver -k 2>/dev/null || true; W wineserver -w 2>/dev/null || true; }
  say "$(wine --version 2>/dev/null), $(date -Iseconds), Xvfb 1280x900x24, prefix $p"
  rm -rf "${p:?}"; W wine wineboot -i >/dev/null 2>&1 || true
  [ -d "$p/drive_c" ] || { say "FAIL: no prefix"; return 1; }
  if [ "$tag" = setup ]; then
    say "$(sha256sum "$setup")"; t=$SECONDS
    W wine "$setup" /S >"$out/$tag-install.txt" 2>&1 || true; W wineserver -w 2>/dev/null || true
    say "installed for this user (/S) in $((SECONDS - t)) s"
    exe=$(find "$p/drive_c" -iname kao-the-kangaroo.exe -path '*Programs*' | head -1)
  else
    say "$(sha256sum "$zip")"; rm -rf "${out:?}/portable"; mkdir -p "$out/portable"; (cd "$out/portable" && unzip -q "$zip")
    exe=$(find "$out/portable" -maxdepth 2 -iname kao-the-kangaroo.exe | head -1)
  fi
  [ -n "$exe" ] || { say "FAIL: no program"; return 1; }
  say "program $(sha256sum "$exe" | cut -c1-64) ${exe#"$out"/}"
  watch() { # name [NAME=value]: started as a player would, screenshots of the desktop, nothing touched
    local name=$1 t0; shift; t0=$(date +%s%N)
    ( cd "$(dirname "$exe")" && W env "$@" wine "$exe" >"$out/$tag-$name.txt" 2>&1 & )
    for s in 2 4 6 9 13 18; do
      while [ $(( ($(date +%s%N) - t0) / 1000000 )) -lt $((s * 1000)) ]; do sleep 0.1; done
      import -display "$disp" -window root "$out/$tag-$name-$(printf %02d $s)s.png" 2>/dev/null || true
      say "$name $s s: $(identify -format '%k colours' "$out/$tag-$name-$(printf %02d $s)s.png" 2>/dev/null)"
    done
    stop
  }
  drive() { # mode
    ( cd "$(dirname "$exe")" && W wine "$exe" --mute-audio --remote-debugging-port="$port" >"$out/$tag-$1.txt" 2>&1 & )
    timeout 200 node "$root/tools/desktop-check.mjs" --cdp "$port" --mode "$1" --out "$out/$tag" 2>&1 | tee -a "$log" || say "FAIL $1"
    stop
  }
  watch cold-1; mkdir -p "$out/profile-$tag"; rm -rf "${out:?}/profile-$tag"/*
  watch cold-2 "KAO_USER_DATA=Z:$(echo "$out/profile-$tag" | tr / '\\')"
  drive play
  watch restart-1; watch restart-2
  drive verify
  say "done"
}
[ "$only" = zip ] || ( one setup :94 9252 ) &
[ "$only" = setup ] || ( one zip :95 9253 ) &
wait
