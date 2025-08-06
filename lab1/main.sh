#!/bin/bash
ls
g++ -c main.cpp
g++ -o main main.o -lpthread
rm main.o
./main
rm main
