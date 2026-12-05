#!/bin/bash
# Gold Box Game Engine: the updater's network half (the port's menu runs
# it: Check for Updates). As Pocket Curator's updater: everything goes
# through the firmware's own curl, nothing touches the live install - a
# release is downloaded, verified and unpacked into <gamedir>/.update/
# staged/, READY written last; the launch script applies it at the start
# of the next launch.
#
#   update.sh check                        -> TAG v0.3.0 / ZIP <url> / SHA <url> / PRE 0|1, STABLE_* / PREREL_*, NOTE <tag> <line>
#   update.sh fetch <tag> <zip> <sha> <gamedir>   -> STAGED v0.3.0
# A problem is one line: ERROR <what to tell the player>.
REPO="tomtombombadil/PM-GoldBoxGameEngine"
API="${GOLDBOX_RELEASES_URL:-https://api.github.com/repos/$REPO/releases?per_page=20}"

fail() { echo "ERROR $*"; exit 1; }
command -v curl >/dev/null 2>&1 || fail "curl not found on this firmware."

excuse() {
  if [ "$(date +%Y)" -lt 2026 ]; then
    echo "Can't reach GitHub: the device's clock is wrong ($(date +%F)). Connect Wi-Fi, wait a minute, try again."
  else
    echo "Can't reach GitHub. Is Wi-Fi connected?"
  fi
}

case "$1" in
check)
  json="$(curl -sfL --connect-timeout 10 -m 25 -H 'Accept: application/vnd.github+json' "$API")" || fail "$(excuse)"
  # The list is newest first, pre-releases included; GitHub prints a field a line. Per release: its tag,
  # prerelease, port zip, checksum and notes (its "body" - the CHANGELOG section). Printed: the newest of all
  # (TAG / ZIP / SHA / PRE, as before), the newest stable (STABLE_*) and the newest pre-release (PREREL_*), and
  # the notes of those two a line at a time (NOTE <tag> <line>) - Pocket Curator's two channels (v0.54.1)
  printf '%s\n' "$json" | awk '
    function out(k, i) { if (i) { print k "_TAG " tag[i]; print k "_ZIP " zip[i]; print k "_SHA " sha[i] } }
    function notes(i,   b, n, a, j, c) {
      if (!i || done[tag[i]]++) return
      b = body[i]; gsub(/\\r/, "", b); gsub(/\\t/, " ", b); gsub(/\\"/, "\"", b); gsub(/\\\\/, "\\", b)
      n = split(b, a, /\\n/); c = 0
      for (j = 1; j <= n && c < 80; j++) { print "NOTE " tag[i] " " a[j]; c++ }
    }
    /"tag_name":/ { r++; t = $0; sub(/.*"tag_name": *"/, "", t); sub(/".*/, "", t); tag[r] = t }
    /"prerelease":/ && r { pre[r] = ($0 ~ /true/) }
    /"browser_download_url":/ && r {
      u = $0; sub(/.*"browser_download_url": *"/, "", u); sub(/".*/, "", u)
      if (u ~ /goldbox_port-v[0-9.]+\.zip$/) zip[r] = u; else if (u ~ /goldbox_port-v[0-9.]+\.zip\.sha256$/) sha[r] = u }
    /"body":/ && r { b = $0; sub(/^[^"]*"body": *"/, "", b); sub(/",? *$/, "", b); body[r] = b }
    END {
      for (i = 1; i <= r; i++) if (zip[i]) { if (!any) any = i; if (pre[i] && !p) p = i; if (!pre[i] && !s) s = i }
      if (!any) { print "ERROR No release found on GitHub yet."; exit 1 }
      print "TAG " tag[any]; print "ZIP " zip[any]; print "SHA " sha[any]; print "PRE " (pre[any] ? 1 : 0)
      out("STABLE", s); out("PREREL", p); notes(s); notes(p)
    }' || exit 1
  ;;
fetch)
  tag="$2"; zip_url="$3"; sha_url="$4"; game="$5"
  [ -n "$tag" ] && [ -n "$zip_url" ] && [ -d "$game" ] || fail "update.sh fetch: bad arguments."
  command -v unzip >/dev/null 2>&1 || fail "unzip not found on this firmware."
  free_kb=$(df -Pk "$game" 2>/dev/null | awk 'NR==2 {print $4}')
  [ -z "$free_kb" ] || [ "$free_kb" -ge 30720 ] || fail "Not enough free space ($((free_kb / 1024)) MB free, 30 MB needed)."
  up="$game/.update"
  rm -rf "$up"; mkdir -p "$up" || fail "Can't write to the card."
  curl -sfL --connect-timeout 10 -m 600 -o "$up/update.zip" "$zip_url" \
    || { rm -rf "$up"; fail "Download failed. Check Wi-Fi and try again."; }
  # (the release's checksum: when the release has one it MUST be fetched and match - a failed fetch is no pass;
  # only a firmware without sha256sum goes on unchecked, said in the output - code review m1)
  if [ -n "$sha_url" ]; then
    if command -v sha256sum >/dev/null 2>&1; then
      want="$(curl -sfL --connect-timeout 10 -m 20 "$sha_url" | awk '{print $1}')"
      [ -n "$want" ] || { rm -rf "$up"; fail "Couldn't fetch the download's checksum. Check Wi-Fi and try again."; }
      got="$(sha256sum "$up/update.zip" | awk '{print $1}')"
      [ "$got" = "$want" ] || { rm -rf "$up"; fail "The download failed its integrity check. Try again."; }
    else
      echo "NOTE no sha256sum on this firmware: the download's checksum not checked (the zip's own test still is)"
    fi
  else
    echo "NOTE the release has no checksum file: not checked (the zip's own test still is)"
  fi
  unzip -tqq "$up/update.zip" >/dev/null 2>&1 || { rm -rf "$up"; fail "The downloaded file is damaged. Try again."; }
  unzip -oqq "$up/update.zip" -d "$up/staged" || { rm -rf "$up"; fail "Unpacking failed (card full?)."; }
  [ -f "$up/staged/goldbox/VERSION" ] || { rm -rf "$up"; fail "That release isn't a Gold Box Game Engine package."; }
  rm -f "$up/update.zip"
  echo "$tag" > "$up/READY"       # last: its presence says the staged copy is whole
  sync 2>/dev/null
  echo "STAGED $tag"
  ;;
*) fail "update.sh: check | fetch" ;;
esac
