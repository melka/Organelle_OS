sudo adduser music (pw music)
sudo mkdir /sdcard
sudo mkdir -p /sdcard/Patches/Utilities
sudo chown -R music:music /sdcard
sudo mkdir /usbdrive
sudo chown music:music /usbdrive

rt stuff in limits.conf from https://github.com/critterandguitari/Organelle_M_rootfs/blob/master/steps.md 
/boot/config.txt

[pi4]
disable_splash=1
boot_delay=0
arm_freq=1800
#dtparam=i2c_arm=on
#dtparam=i2s=on
#dtparam=spi=on
camera_auto_detect=0
display_auto_detect=0
max_framebuffers=2
disable_fw_kms_setup=1
hdmi_force_hotplug=1
disable_overscan=1
arm_boost=1
#otg_mode=1
#dtoverlay=i2s-mmap
#dtoverlay=audioinjector-wm8731-audio
#enable_uart=1
#dtoverlay=disable-bt
#dtoverlay=midi-uart0
#dtoverlay=disable-wifi
#dtoverlay=gpio-poweroff,gpiopin=12,active_low="y"
#dtoverlay=pi3-act-led,gpio=24

prepare /home/music by copying files from platforms/organelle_cm/rootfs folder

sudo cp -r platforms/organelle_cm/rootfs/home/music/Pd/ /home/music/
sudo cp platforms/organelle_cm/rootfs/home/music/.bash_profile /home/music/

sudo chown -R music:music /home/music/

Prepare various stuff

sudo apt install -y conky-all libasound2-dev liblo-dev liblo-tools

web app
sudo pip install cython pyliblo3 flask_sock --break-system-packages
/usr/bin/python -u /home/music/fw_dir/web/app.py

Sound stuff
sudo apt-get -y install puredata luarocks csound supercollider


Start test
ssh music@organelle.local
/home/music/fw_dir/mother_pi4_esp32
/usr/bin/puredata -nogui -audiobuf 6 /home/music/fw_dir/mother.pd
