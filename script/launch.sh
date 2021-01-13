#!/bin/bash
clear

if [[ $EUID -ne 0 ]];
then
	sudo $0
	exit 0
fi


DEV=/sys/bus/pci/devices/0000\:01\:00.2/resource2
ls -l $DEV

if false; then

./pcie-tester $DEV 0xf7000000 0x300 0x300 $((1 + $RANDOM % 99))
./pcie-tester $DEV 0xf7101000 0x300

./pcie-tester $DEV 0xf7000000 0x300 0x300 0
./pcie-tester $DEV 0xf7101000 0x300

fi

#./par-io 0xe010
./par-mem $DEV 0xf7000000
