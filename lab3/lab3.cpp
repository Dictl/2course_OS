#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <getopt.h>
#include <stdlib.h>

using namespace std;

pthread_t id1, id2;
int pipefd[2];
clock_t start, now;

typedef struct {
    int flag;
    int num;
} thread_args;

void *proc1(void *args) {
    printf("Поток 1 начал работу\n");
    char buffer[256];

    thread_args *targs = (thread_args *)args;
    while (targs->flag == 0) {
        now = clock();
        double seconds = (double)(now - start) / CLOCKS_PER_SEC;
        snprintf(buffer, sizeof(buffer), "Время: %lf", seconds);
        ssize_t rv = write(pipefd[1], buffer, sizeof(buffer));
        if (rv == -1) {
            perror("ошибка");
        }
        if (rv == 0) {
            perror("невозможность записи");
        }
        if (rv > 0) {
            printf("Успешно записано %zd байт(а)\n", rv);
        }
        sleep(targs->num == 1 ? 1 : 2);
    }
    pthread_exit((void*)1);
}

void *proc2(void *args) {
    printf("Поток 2 начал работу\n");
    char buffer[256];

    thread_args *targs = (thread_args *)args;
    while (targs->flag == 0) {
        memset(buffer, 0, sizeof(buffer)); // очистка буфера
        ssize_t rv = read(pipefd[0], buffer, sizeof(buffer));
        if (rv == -1) {
            perror("ошибка");
        }
        if (rv == 0) {
            perror("достигнут конец файла");
        }
        if (rv > 0) {
            printf("Принято сообщение: %s\n", buffer);
        }
        sleep(1);
    }
    pthread_exit((void*)2);
}

void set_nonblocking() {
    int flags = fcntl(pipefd[0], F_GETFL);
    if (flags == -1) {
        perror("fcntl F_GETFL");
        exit(EXIT_FAILURE);
    }

    if (fcntl(pipefd[0], F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl F_SETFL read end");
        exit(EXIT_FAILURE);
    }

    flags = fcntl(pipefd[1], F_GETFL);
    if (flags == -1) {
        perror("fcntl F_GETFL");
        exit(EXIT_FAILURE);
    }

    if (fcntl(pipefd[1], F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl F_SETFL write end");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    int mode = 0; // 0 - pipe(), 1 - pipe2(), 2 - pipe() + fcntl()
    int opt;

    // Обработка аргументов командной строки
    while ((opt = getopt(argc, argv, "m:")) != -1) {
        if (opt == -1) break;

        switch (opt) {
            case 'm':
                mode = atoi(optarg);
                if (mode < 0 || mode > 2) {
                    fprintf(stderr, "Неверный режим. Используйте 0, 1 или 2\n");
                    exit(EXIT_FAILURE);
                }
                break;
            default:
                fprintf(stderr, "Использование: %s -m [0|1|2]\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    printf("Программа начала работу (режим %d)\n", mode);

    thread_args args1;
    thread_args args2;
    args1.flag = 0;
    args1.num = 1;
    args2.flag = 0;
    args2.num = 2;
    int *exitcode1, *exitcode2;

    start = clock();

    printf("Нажмите ENTER для завершения работы\n");

    // Создание канала в зависимости от выбранного режима
    switch (mode) {
        case 0: // с блокировками
            if (pipe(pipefd) == -1) {
                perror("pipe");
                exit(EXIT_FAILURE);
            }
            break;
        case 1: // pipe2 без блокировок
            if (pipe2(pipefd, O_NONBLOCK) == -1) {
                perror("pipe2");
                exit(EXIT_FAILURE);
            }
            break;
        case 2: // pipe + fcntl
            if (pipe(pipefd) == -1) {
                perror("pipe");
                exit(EXIT_FAILURE);
            }
            set_nonblocking();
            break;
    }

    pthread_create(&id1, NULL, proc1, &args1);
    pthread_create(&id2, NULL, proc2, &args2);

    getchar();

    args2.flag = 1;
    pthread_join(id2, (void**)&exitcode2);
    printf("exitcode = %p\n", exitcode2);
    printf("Поток 2 закончил работу\n");

    args1.flag = 1;
    pthread_join(id1, (void**)&exitcode1);
    printf("exitcode = %p\n", exitcode1);
    printf("Поток 1 закончил работу\n");

    sleep(3);
    close(pipefd[0]);
    close(pipefd[1]);
    printf("Программа завершена\n");
    return 0;
}