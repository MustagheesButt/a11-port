#!/bin/sh
# Log changes in the PM8953 codec's headset-detect registers for $1 seconds.
R=/sys/kernel/debug/regmap/0-01/registers
end=$(( $(date +%s) + ${1:-180} )); last=""
while [ $(date +%s) -lt $end ]; do
	cur=$(grep -E '^(f010|f144|f147|f150|f151|f158|f159|f15a):' $R | tr '\n' ' ')
	[ "$cur" != "$last" ] && echo "$(date +%T.%N | cut -c1-12) $cur" && last=$cur
	sleep 0.02
done
grep -E "mbhc" /proc/interrupts
