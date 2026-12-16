#!/usr/bin/env bash
set -euo pipefail

PORT="${1:-/dev/ttyACM0}"
BAUD="${2:-115200}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SENDER_SCRIPT="$SCRIPT_DIR/send_unix_time.sh"

if [[ ! -x "$SENDER_SCRIPT" ]]; then
  echo "Missing executable sender script: $SENDER_SCRIPT" >&2
  echo "Run: chmod +x $SENDER_SCRIPT" >&2
  exit 1
fi

SYSTEMD_USER_DIR="$HOME/.config/systemd/user"
SERVICE_FILE="$SYSTEMD_USER_DIR/unix-time-sender.service"
TIMER_FILE="$SYSTEMD_USER_DIR/unix-time-sender.timer"

mkdir -p "$SYSTEMD_USER_DIR"

cat >"$SERVICE_FILE" <<EOF
[Unit]
Description=Send current Unix time to serial device

[Service]
Type=oneshot
ExecStart=$SENDER_SCRIPT $PORT $BAUD --once
EOF

cat >"$TIMER_FILE" <<EOF
[Unit]
Description=Run Unix time serial sender every minute

[Timer]
OnBootSec=20s
OnUnitActiveSec=10seconds
Persistent=true

[Install]
WantedBy=timers.target
EOF

systemctl --user daemon-reload
systemctl --user enable --now unix-time-sender.timer

echo "Installed user timer: unix-time-sender.timer"
echo "Port: $PORT"
echo "Baud: $BAUD"
echo
echo "Check status:"
echo "  systemctl --user status unix-time-sender.timer"
echo "  journalctl --user -u unix-time-sender.service -f"
