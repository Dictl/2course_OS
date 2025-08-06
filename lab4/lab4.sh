#!/bin/bash

g++ -c lab4_d.cpp
g++ -c lab4_p.cpp
g++ -o lab4_d lab4_d.o
g++ -o lab4_p lab4_p.o

echo "Программы скомпилированы"
echo "Пример запуска: ./lab4_p arg1 arg2 arg3 [arg4] [arg5]"


./lab4_p "$@"

rm lab4_p lab4_d