#!/bin/bash

if [ "$1" = "1" ]; then
    g++ -c lab6_1.cpp
    g++ -o lab6_1 lab6_1.o -lpthread
    rm lab6_1.o

    ./lab6_1

    rm lab6_1

elif [ "$1" = "2" ]; then
    g++ -c lab6_2.cpp
    g++ -o lab6_2 lab6_2.o -lpthread
    rm lab6_2.o

    ./lab6_2

    rm lab6_2

else
    echo "Использование: $0 {1|2}"
    echo "  1 - компиляция и запуск lab6_1.cpp"
    echo "  2 - компиляция и запуск lab6_2.cpp"
fi