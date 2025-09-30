#!/bin/bash

gcc programm1.c -o app1
gcc programm2.c -o app2
gcc programm3.c -o app3

g++ forchild1.cpp -o forchild1.out
gcc forchild2.c -o forchild2.out -lm
gcc forchild3.c -o forchild3.out -lm