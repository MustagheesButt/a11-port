#!/bin/bash
cd /mnt/mass_samsng/embedded/a11-port
source /tmp/waitup.sh
for n in 1 2 3; do
  echo "reboot $n:"
  ssh -o BatchMode=yes root@172.16.42.1 "systemctl reboot" 2>/dev/null
  sleep 15
  waitup || exit 1
  ssh -o BatchMode=yes root@172.16.42.1 "journalctl -b -u a11-usb-watch --no-pager -o cat | grep -v ^Start | grep -v ^Finish | sed s/^/\ \ service:\ /"
done
