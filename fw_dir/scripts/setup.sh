#!/bin/sh
sudo systemctl stop serial-getty@ttymxc0.service
sudo dmesg -n 1
#amixer set Master 192-
#amixer set Master 170+
amixer set Master 127-
amixer set Master 127+
#amixer set 'Capture' 'LINE_IN'

echo Audio Setup Finished
