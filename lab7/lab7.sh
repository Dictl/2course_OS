#!/bin/bash

mkdir -p lab7

if [ "$1" = "1" ]; then
    g++ -c lab7_1.cpp
    g++ -o lab7_1 lab7_1.o -lpthread
    rm lab7_1.o

    ./lab7_1

    rm lab7_1

elif [ "$1" = "2" ]; then
    g++ -c lab7_2.cpp
    g++ -o lab7_2 lab7_2.o -lpthread
    rm lab7_2.o

    ./lab7_2

    rm lab7_2

else
    echo "Использование: $0 {1|2}"
    echo "  1 - компиляция и запуск lab7_1.cpp"
    echo "  2 - компиляция и запуск lab7_2.cpp"
fi

rm -rf lab7
