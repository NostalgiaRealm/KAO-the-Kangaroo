#!/bin/sh
# Makes a launcher for the host's Chromium from inside the distrobox (see the kao-browser-test-launch recipe): a folder
# with a copy of the host loader and links to every Chromium file, the binary and its crash handler run through that
# loader. Prints the launcher's path. Usage: tools/parity/chromium-wrap.sh <dir>
set -eu
D=${1:?dir}
H=/run/host/usr/lib64
LP="$H:$H/samba:$H/chromium-browser"
mkdir -p "$D"
cp -f "$H/ld-linux-x86-64.so.2" "$D/ld-linux-x86-64.so.2"
for f in "$H"/chromium-browser/*; do b=$(basename "$f"); [ "$b" = chrome_crashpad_handler ] && continue; ln -sfn "$f" "$D/$b"; done
printf '#!/bin/sh\nexec "%s/ld-linux-x86-64.so.2" --library-path "%s" "%s/chrome_crashpad_handler" "$@"\n' "$D" "$LP" "$H/chromium-browser" > "$D/chrome_crashpad_handler"
printf '#!/bin/sh\nexec "%s/ld-linux-x86-64.so.2" --library-path "%s" "%s/chromium-browser" "$@"\n' "$D" "$LP" "$D" > "$D/run.sh"
chmod +x "$D/chrome_crashpad_handler" "$D/run.sh"
echo "$D/run.sh"
