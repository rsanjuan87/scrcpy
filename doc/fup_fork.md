# FUP fork of scrcpy

This fork follows the official scrcpy and adds the changes the FUP desktop app needs for windows
that mirror one Android app on a virtual display. FUP runs the official client and uses the server
built from this branch (`SCRCPY_SERVER_PATH`).

## Changes on top of upstream

All changes are in the server and only affect flex displays (`--new-display` with `-x`), except
the portrait fix in `Size.constrain()`.

- **No size limit for a flex display.** The display follows the client window at its real size,
  keeping the window aspect ratio. There is no `max-size` clamp and the declared encoder
  capabilities are not applied.
- **Software encoder fallback.** If the hardware encoder rejects the size, the server switches to
  the software encoder (`c2.android.*` preferred) at the same size instead of downsizing.
- **Real encoder limit.** If the software encoder rejects the size too (its real limit is around
  2.5k px on many phones, and no encoder of the phone goes beyond), the size shrinks by 8% per
  attempt, keeping the aspect ratio, until it is accepted. The limit found is kept for the next
  resizes, and the client scales the picture to fill the window (`--render-fit=letterbox`).
- **Portrait sizes (`Size.constrain`).** The major range uses the widest of the width and height
  ranges, and the minor range is queried in the right orientation, so a portrait size is no
  longer clamped to the landscape limits.
- **Software encoder retries** (non flex): shrink by 15% per attempt instead of using the
  declared capabilities, which are far below what a software encoder really supports.

## Branches

- `main`: this line (upstream release + FUP changes).
- `bck/*`: snapshots of previous states, kept for reference. `bck/main-remote` is the old `main`
  based on 3.3.x with the `:r` resizable display, `--exit-on-close` and `--get-app-icon`.

## Updating to a new upstream release

```sh
git fetch genymobile --tags
git switch -c update/vX.Y main
git rebase vX.Y            # or: git merge vX.Y
# rebuild the server and test resizing a window of a mirrored app past 1920 px
git switch main && git merge --ff-only update/vX.Y
```

Build the server without Gradle:

```sh
ANDROID_HOME=$HOME/Library/Android/sdk ANDROID_PLATFORM=37.0 ANDROID_BUILD_TOOLS=37.0.0 \
BUILD_DIR=/tmp/scrcpy_srv server/build_without_gradle.sh
```
