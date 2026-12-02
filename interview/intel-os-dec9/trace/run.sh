#!/bin/sh
# Trace one read() from user space to the virtio-blk disk and back.
# Needs: gcc, bpftrace, sudo. Creates ~/trace-data.bin (4 MB) on first run.
set -e
cd "$(dirname "$0")"
[ -f "$HOME/trace-data.bin" ] || head -c 4194304 /dev/urandom > "$HOME/trace-data.bin"
sed "s|/home/jd/trace-data.bin|$HOME/trace-data.bin|" readdemo.c > /tmp/readdemo.c
gcc -O0 -g -o readdemo /tmp/readdemo.c
for s in path.bt path2.bt; do
	sync && echo 3 | sudo tee /proc/sys/vm/drop_caches >/dev/null
	sudo bpftrace "$s" -c ./readdemo
done
