#!/bin/bash

if [ "$1" = "1" ]; then
    g++ -c lab5.cpp
    g++ -o lab5 lab5.o -lpthread
    rm lab5.o

    ./lab5

    rm lab5

elif [ "$1" = "2" ]; then
    g++ -c lab5_2.cpp
    g++ -o lab5_2 lab5_2.o -lpthread
    rm lab5_2.o

    ./lab5_2

    rm lab5_2

elif [ "$1" = "3" ]; then
    tail -f text.txt

else
    echo "Использование: $0 {1|2|3}"
    echo "  1 - компиляция и запуск lab5.cpp"
    echo "  2 - компиляция и запуск lab5_2.cpp"
    echo "  3 - просмотр text.txt в реальном времени (tail -f)"
fi