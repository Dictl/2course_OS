#!/bin/bash
g++ -c main3.cpp
g++ -o main3 main3.o -lpthread
rm main3.o
./main3
rm main3