# Serial Unix Time Sender

This project keeps an Arduino-compatible board's clock updated by sending the current Unix/POSIX time over serial.

## Files

- `sketch_dec11a.ino`: Arduino sketch that reads Unix time from serial and sets system time.
- `send_unix_time.sh`: Sends current Unix time to a serial port.
- `setup_time_sender_service.sh`: Installs a user-level systemd timer to send time every minute.

## Requirements

- Linux host with `bash`, `stty`, and `systemd --user`
- Serial device available (default: `/dev/ttyACM0`)
- Write permission to serial port (often via `dialout` group)

## Quick Start

1. Flash `sketch_dec11a.ino` to your board.
2. From this folder, install and start the timer:

```bash
./setup_time_sender_service.sh /dev/ttyACM0 115200
```

This creates:

- `~/.config/systemd/user/unix-time-sender.service`
- `~/.config/systemd/user/unix-time-sender.timer`

The timer runs every minute and sends the current Unix time as a newline-terminated integer.

## Manual Usage

Send once:

```bash
./send_unix_time.sh /dev/ttyACM0 115200 --once
```

Run continuously (every minute):

```bash
./send_unix_time.sh /dev/ttyACM0 115200
```

You can also use environment variables:

```bash
PORT=/dev/ttyACM0 BAUD=115200 ./send_unix_time.sh
```

## Service Management

Check timer status:

```bash
systemctl --user status unix-time-sender.timer
```

View send logs:

```bash
journalctl --user -u unix-time-sender.service -f
```

Stop and disable timer:

```bash
systemctl --user disable --now unix-time-sender.timer
```

Re-enable timer:

```bash
systemctl --user enable --now unix-time-sender.timer
```

## Permissions

If you get write errors for the serial device:

```bash
sudo usermod -aG dialout "$USER"
```

Then log out and back in.

## Run Without Active Login Session

To keep the user timer running when you are not logged in:

```bash
loginctl enable-linger "$USER"
```

## Notes

- The Arduino sketch uses UK timezone rules (`GMT/BST`) and accepts Unix epoch seconds from serial.
- Input format expected by the sketch is a decimal timestamp followed by newline.
