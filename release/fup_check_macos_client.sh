#!/bin/bash
# FUP: check that an unpacked macOS client is self-contained.
#
# Usage: release/fup_check_macos_client.sh <dir-with-scrcpy> [expected-version]
#   - every Mach-O in the directory may only link /usr/lib and /System/Library
#   - no @rpath / Homebrew / absolute references to other places
#   - `scrcpy --version` runs with a clean environment (no PATH extras, no DYLD_*)
set -eu

DIR="${1:?Syntax: $0 <dir-with-scrcpy> [expected-version]}"
EXPECTED="${2:-}"
[[ -x "$DIR/scrcpy" ]] || { echo "No executable $DIR/scrcpy" >&2; exit 1; }

bad=0
while IFS= read -r f
do
    if ! file "$f" | grep -q 'Mach-O'
    then
        continue
    fi
    own="$(otool -D "$f" | tail -n +2 || true)"
    while IFS= read -r dep
    do
        case "$dep" in
            /usr/lib/*|/System/Library/*) ;;
            *)
                [[ "$dep" = "$own" ]] && continue
                echo "NOT SELF-CONTAINED: $f -> $dep" >&2
                bad=1
                ;;
        esac
    done < <(otool -L "$f" | tail -n +2 | awk '{print $1}')
done < <(find "$DIR" -type f)
[[ "$bad" = 0 ]] || exit 1
echo "otool: only /usr/lib and /System/Library references"

# Clean environment: no Homebrew in PATH, no DYLD_*, no inherited variables
out="$(env -i HOME="${TMPDIR:-/tmp}" PATH=/usr/bin:/bin "$DIR/scrcpy" --version 2>&1 || true)"
echo "$out" | head -3
echo "$out" | head -1 | grep -q '^scrcpy ' || { echo "scrcpy --version did not run" >&2; exit 1; }
if [[ -n "$EXPECTED" ]]
then
    echo "$out" | head -1 | grep -q "^scrcpy $EXPECTED" \
        || { echo "Unexpected version, wanted $EXPECTED" >&2; exit 1; }
fi
echo "OK: $DIR is self-contained"
