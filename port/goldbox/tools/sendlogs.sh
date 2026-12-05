#!/bin/bash
# Gold Box Game Engine: Send Logs - uploads the port's logs (text only, never
# game files) with the firmware's curl to the developer's log relay, a small
# web script that emails them on (tools/logrelay/Code.gs in the repo). The
# player's reply address, if they gave one, goes with them.
#   sendlogs.sh <gamedir> <version> [reply address] [a game state - Developer Mode's Export Game State]
# -> SENT <n> [thanks]   or   ERROR <what to tell the player>
game="$1"; ver="$2"; reply="$3"; state="$4"
RELAY="${GOLDBOX_RELAY_URL:-https://script.google.com/macros/s/AKfycbwzwY0ThckpiiYTi0npBbaCzLvE5ppzWmilPtgH-w4uclPy28K9YXqqs8jolAJIm3bh/exec}"
fail() { echo "ERROR $*"; exit 1; }
[ -d "$game" ] || fail "The port's folder wasn't found."
# device.txt is written by the launch script at every start (empty on a full card - still sent): with none
# at all the program was started by hand (a PC copy, a test), not by PortMaster - nothing to send
# (Tom, 2026-12-05: such a run emailed a state with no device or log)
[ -e "$game/device.txt" ] || fail "Start the port from PortMaster's Ports menu to send logs."
command -v curl >/dev/null 2>&1 || fail "curl not found on this firmware."

# What the launch script wrote about this device (device.txt: name=value)
field() { sed -n "s/^$1=//p" "$game/device.txt" 2>/dev/null | head -n 1; }

tmp="$game/.sendlogs"
rm -rf "$tmp"; mkdir -p "$tmp" || fail "Couldn't write in the port's folder."
trap 'rm -rf "$tmp"' EXIT

args=(-sS -L --connect-timeout 10 -m 180
      --data-urlencode "app=goldbox" --data-urlencode "version=$ver"
      --data-urlencode "device=$(field device)" --data-urlencode "firmware=$(field firmware)"
      --data-urlencode "portmaster=$(field portmaster)" --data-urlencode "screen=$(field screen)"
      --data-urlencode "reply=$reply")
n=0
# <file> <name it goes under> <most bytes: its end is what matters>
add() {
  [ -s "$1" ] && [ "$n" -lt 12 ] || return 0
  tail -c "$3" "$1" > "$tmp/$2" 2>/dev/null || return 0
  args+=(--data-urlencode "file:$2@$tmp/$2")
  n=$((n + 1))
}
# (Developer Mode: the game state first - the relay takes up to 3 MB)
[ -n "$state" ] && add "$state" "state.txt" 2800000
# This run's log, the run before, the updater's, the device, the settings,
# and what the engine wrote about each game
add "$game/log.txt" "log.txt" 600000
add "$game/log.prev.txt" "log.prev.txt" 300000
add "$game/device.txt" "device.txt" 4000
add "$game/update.log" "update.log" 60000
add "$game/conf/settings.cfg" "settings.cfg" 8000
# (the last scan's own log - log.txt is replaced at each start: v0.57.3)
add "$game/games/_CYD/SCANLOG.TXT" "scanlog.txt" 400000
for f in "$game"/games/_CYD/*.TXT "$game"/games/_CYD/*/*.TXT; do
  [ -f "$f" ] || continue
  # (a journal's text is the player's game, the scan's marks say nothing: not logs)
  case "$f" in */BOOK.TXT|*/PMSCAN.TXT|*/PMPREP.TXT|*/_CYD/SCANLOG.TXT) continue ;; esac
  rel="${f#"$game"/games/_CYD/}"
  add "$f" "engine_$(printf '%s' "$rel" | tr -c 'A-Za-z0-9._-' '_')" 60000
done
[ "$n" -gt 0 ] || fail "There are no logs to send yet."

out="$(curl "${args[@]}" "$RELAY" 2>"$tmp/curl.err")" ||
  fail "Couldn't reach the log service. Is Wi-Fi connected? ($(head -c 80 "$tmp/curl.err" | tr '\n' ' '))"
case "$out" in
  "OK "*)    echo "SENT $n$(case "$out" in *thanks*) echo ' thanks' ;; esac)" ;;
  "ERROR "*) fail "The log service said: ${out#ERROR }" ;;
  *)         fail "The log service gave an answer the port didn't expect. Try again later." ;;
esac
