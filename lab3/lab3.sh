#!/bin/bash
g++ -c lab3.cpp
g++ -o lab3 lab3.o -lpthread
rm lab3.o

echo "Выберите режим работы программы:"
echo "1) pipe() с блокировками"
echo "2) pipe2() без блокировок"
echo "3) pipe() + fcntl() без блокировок"
echo -n "Введите номер режима (1-3): "

read choice

case $choice in
    1)
        echo "Запуск с pipe() с блокировками"
        ./lab3 -m 0
        ;;
    2)
        echo "Запуск с pipe2() без блокировок"
        ./lab3 -m 1
        ;;
    3)
        echo "Запуск с pipe() + fcntl() без блокировок"
        ./lab3 -m 2
        ;;
    *)
        echo "Ошибка: неверный выбор. Введите число от 1 до 3."
        exit 1
        ;;
esac

rm lab3