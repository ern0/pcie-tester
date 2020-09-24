#!/bin/bash
clear

./pcie-tester \
	0xf7105000 \
	/sys/bus/pci/devices/0000\:01\:00.0/resource5
