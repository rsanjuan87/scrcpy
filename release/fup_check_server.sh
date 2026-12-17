#!/bin/bash
# FUP: check that a scrcpy-server is the one of this fork.
#
# Usage: release/fup_check_server.sh <scrcpy-server> <expected-version>
#   - it is a zip with classes.dex
#   - it carries the version the client expects (the client refuses any other one)
#   - it contains the FUP flex-display changes (see doc/fup_fork.md)
set -eu

SERVER="${1:?Syntax: $0 <scrcpy-server> <expected-version>}"
VERSION="${2:?Syntax: $0 <scrcpy-server> <expected-version>}"

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
unzip -q -o "$SERVER" classes.dex -d "$TMP"

# Strings in a dex are length-prefixed, so ask for 3-character strings too
strs="$TMP/strings.txt"
strings -a -n 3 "$TMP/classes.dex" > "$strs"

grep -qx "$VERSION" "$strs" || { echo "Server does not carry version $VERSION" >&2; exit 1; }
# Marker of the software-encoder fallback of the flex display
grep -q 'switching to the software encoder' "$strs" \
    || { echo "FUP patch missing: software encoder fallback" >&2; exit 1; }
echo "OK: $SERVER is version $VERSION and has the FUP changes"
