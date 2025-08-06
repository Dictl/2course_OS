#!/bin/bash

if [ "$1" = "1" ]; then
    g++ -c client.cpp
    g++ -o client client.o -lpthread
    rm client.o

    ./client

    rm client

elif [ "$1" = "2" ]; then
    g++ -c server.cpp
    g++ -o server server.o -lpthread
    rm server.o

    ./server

    rm server

else
    echo "Использование: $0 {1|2}"
    echo "  1 - компиляция и запуск client.cpp"
    echo "  2 - компиляция и запуск server.cpp"
fi