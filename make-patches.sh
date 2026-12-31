#!/bin/bash
# Regenerate kernel-a11q.patch and lk2nd-a11q.patch from the linux/ and lk2nd/ branches.
# The real Bluetooth and Wi-Fi addresses in the device tree identify one phone, so the
# patch gets dummy ones. Use this instead of plain "git format-patch".
set -euo pipefail; cd "$(dirname "$0")"
git -C linux format-patch -q --stdout v7.1.3-r0..a11q | python3 -c '
import re, sys
s = sys.stdin.buffer.read().decode("utf-8", "surrogateescape")
six = r"\[(?:[0-9a-fA-F]{2} ){5}[0-9a-fA-F]{2}\]"
s = re.sub(r"(local-bd-address = )" + six + r";[^\n]*", r"\1[01 00 00 00 00 02];\t/* dummy 02:00:00:00:00:01, little endian: use your own */", s)
s = re.sub(r"(local-mac-address = )" + six + r";[^\n]*", r"\1[02 00 00 00 00 02];\t/* dummy: use your own */", s)
sys.stdout.buffer.write(s.encode("utf-8", "surrogateescape"))
' > kernel-a11q.patch
git -C lk2nd format-patch -q --stdout origin/main..a11q > lk2nd-a11q.patch
grep -c '^Subject: \[PATCH' kernel-a11q.patch lk2nd-a11q.patch
