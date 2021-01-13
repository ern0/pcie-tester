#!/bin/bash
clear

if [[ $EUID -ne 0 ]];
then
	sudo $0
	exit 0
fi


DEV=/sys/bus/pci/devices/0000\:01\:00.2/resource2
ADDR=0xf7100000
OFFS=0x300
ls -l $DEV

./pcie-tester $DEV $ADDR $OFFS 0x000 0xffffffff
sleep 1
./pcie-tester $DEV $ADDR $OFFS 0x000 0
sleep 1

#./par-io 0xe010
./par-mem $DEV $OFFS
