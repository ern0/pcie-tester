#!/bin/bash
clear

if [[ $EUID -ne 0 ]];
then
	sudo $0
	exit 0
fi

./par-io 0xe010
#./pcie-tester 0xf7105000 0x300 0x300 65
