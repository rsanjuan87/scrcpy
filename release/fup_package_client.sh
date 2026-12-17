#!/bin/bash
# FUP: package a client built by release/build_<os>.sh, without adb.
#
# FUP downloads adb separately from Google (platform-tools), so the archives of this
# fork do not carry the copy of adb that upstream puts in dist/. Everything else is
# the upstream packaging (release/package_client.sh), including the scrcpy-server
# that must already be at release/work/build-server/server/scrcpy-server.
#
# Usage: VERSION=v5.1 release/fup_package_client.sh <target> <format>
#   <target>  macos-aarch64, macos-x86_64, linux-x86_64, win64
#   <format>  tar.gz or zip
set -ex
cd "$(dirname "${BASH_SOURCE[0]}")"
. build_common

if [[ $# != 2 ]]
then
    echo "Syntax: $0 <target> <format>" >&2
    exit 1
fi

DIST="$WORK_DIR/build-$1/dist"
[[ -d "$DIST" ]] || { echo "Missing $DIST (run the build script first)" >&2; exit 1; }

# adb comes from the platform-tools zip in tools_manifest.json
rm -f "$DIST"/adb "$DIST"/adb.exe "$DIST"/AdbWinApi.dll "$DIST"/AdbWinUsbApi.dll \
      "$DIST"/NOTICE.txt "$DIST"/source.properties "$DIST"/package.xml
rm -rf "$DIST"/lib64 "$DIST"/systrace "$DIST"/etc1tool "$DIST"/fastboot "$DIST"/fastboot.exe \
       "$DIST"/make_f2fs "$DIST"/make_f2fs_casefold "$DIST"/mke2fs* "$DIST"/hprof-conv \
       "$DIST"/sqlite3 "$DIST"/dmtracedump "$DIST"/e2fsdroid "$DIST"/sload_f2fs "$DIST"/mke2fs.conf

./package_client.sh "$@"
