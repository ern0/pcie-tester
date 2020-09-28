#!/bin/bash
clear

if [[ $EUID -ne 0 ]];
then
	sudo $0
	exit 0
fi

./pcie-tester 0xf7105000 256 0x70 1
