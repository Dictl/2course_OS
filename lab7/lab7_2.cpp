#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>
#include <string.h>
#include <errno.h>

volatile int flag = 1;
int msgid;
pid_t other_pid;
pthread_t thread;

typedef struct {
    long mtype;
    char buff[256];
} TMessage;

void handle_signal(int sig) {
    printf("Получен сигнал завершения. Завершаем работу.\n");
    flag = 0;
}

void *thread_func(void *arg) {
    TMessage message;
    message.mtype = 1;

    while (flag) {
        memset(&message, 0, sizeof(message));
        if (msgrcv(msgid, &message, sizeof(message.buff), 0, IPC_NOWAIT) == -1) {
            if (errno != ENOMSG) {
                perror("Ошибка при получении сообщения");
            }
        } else {
            printf("Получено сообщение: %s\n", message.buff);
        }
    }
    pthread_exit((void*)2);
}

int main() {
    printf("Программа 2 начала работу\n");

    key_t key = ftok("lab7", 'A');
    if (key == -1) {
        perror("Ошибка ftok");
        exit(1);
    }

    msgid = msgget(key, 0666);
    if (msgid == -1) {
        perror("Очередь не найдена");
        exit(1);
    }

    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR2, &sa, NULL) == -1) {
        perror("Ошибка установки обработчика сигнала");
        exit(1);
    }

    // Получение PID другой программы
    TMessage pidMessage;
    if (msgrcv(msgid, &pidMessage, sizeof(pidMessage.buff), 2, 0) == -1) {
        perror("Ошибка получения PID");
        exit(1);
    }
    other_pid = atoi(pidMessage.buff);
    printf("Получен PID другой программы: %d\n", other_pid);

    // Отправка своего PID
    pidMessage.mtype = 3;
    snprintf(pidMessage.buff, sizeof(pidMessage.buff), "%d", getpid());
    if (msgsnd(msgid, &pidMessage, sizeof(pidMessage.buff), IPC_NOWAIT) == -1) {
        perror("Ошибка отправки PID");
    }

    if (pthread_create(&thread, NULL, thread_func, NULL) != 0) {
        perror("Ошибка создания потока");
        exit(1);
    }

    getchar();
    flag = 0;

    if (kill(other_pid, SIGUSR1) == -1) {
        perror("Ошибка отправки сигнала");
    }

    pthread_join(thread, NULL);
    msgctl(msgid, IPC_RMID, NULL);
    printf("Программа завершена.\n");
    return 0;
}