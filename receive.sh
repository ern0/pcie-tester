#!/bin/bash
clear

echo Connect two ports, unbind driver from /dev/ttyS4, pls.
miniterm.py --exit-char 3 /dev/ttyS5
