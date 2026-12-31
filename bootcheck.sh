#!/bin/bash
# wait for the phone's USB network, then make sure it survives 60 s more
cd /mnt/mass_samsng/embedded/a11-port
waitup() {
  local T0=$(date +%s)
  for i in $(seq 70); do
    sleep 3
    IF=$(ip -br link | awk '/^enx/{print $1}' | tail -1)
    if [ -n "$IF" ]; then
      ip addr add 172.16.42.2/24 dev $IF 2>/dev/null
      ssh -o BatchMode=yes -o ConnectTimeout=3 root@172.16.42.1 true 2>/dev/null && break
    fi
  done
  echo "  ssh up after $(( $(date +%s)-T0 ))s"
  sleep 60
  if ssh -o BatchMode=yes -o ConnectTimeout=5 root@172.16.42.1 "echo -n '  still up 60s later: '; uptime -p; grep -h . /sys/class/typec/port0/data_role /sys/class/typec/port0/power_role" 2>/dev/null; then return 0; else echo "  DROPPED"; return 1; fi
}
echo "flash:"
ssh -o BatchMode=yes -o ConnectTimeout=5 root@172.16.42.1 "systemctl reboot --reboot-argument=download"
for i in $(seq 30); do sleep 3; heimdall detect >/dev/null 2>&1 && break; done
sleep 3
heimdall flash --BOOT out/boot-a11q-sam.img 2>&1 | grep -E "upload successful|ERROR"
waitup || exit 1
for n in 2 3; do
  echo "boot $n (plain reboot):"
  ssh -o BatchMode=yes root@172.16.42.1 "systemctl reboot" 2>/dev/null
  sleep 15
  waitup || exit 1
done
