#!/bin/bash
clear

if [[ $EUID -ne 0 ]];
then
	sudo $0
	exit 0
fi

lspci -v -Dk -s 0000:01:00
#lspci -v -s 0000:01:00
