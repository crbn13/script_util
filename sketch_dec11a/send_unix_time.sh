#!/usr/bin/env bash
set -euo pipefail

PORT="${1:-${PORT:-/dev/ttyACM0}}"
BAUD="${2:-${BAUD:-115200}}"
MODE="${3:-${MODE:-loop}}"

if [[ ! -e "$PORT" ]]; then
  echo "Serial port not found: $PORT" >&2
  exit 1
fi

if [[ ! -w "$PORT" ]]; then
  echo "No write access to serial port: $PORT" >&2
  echo "Tip: add your user to the dialout group, then re-login." >&2
  exit 1
fi

# Configure serial line to match Arduino sketch defaults.
stty -F "$PORT" "$BAUD" cs8 -cstopb -parenb -ixon -ixoff -crtscts -echo raw

send_once() {
  local ts
  ts="$(date +%s)"
  printf '%s\n' "$ts" > "$PORT"
  echo "$(date -Is) sent $ts to $PORT"
}

if [[ "$MODE" == "--once" || "$MODE" == "once" ]]; then
  send_once
  exit 0
fi

while true; do
  send_once
  # Sleep until the next minute boundary.
  sleep "$((60 - 10#$(date +%S)))"
done
