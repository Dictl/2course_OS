#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <semaphore.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <iostream>

using namespace std;

int kbhit()
{
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF)
    {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}


int main() {
    printf("Программа начала работу\n");

    sem_t *sem;
    int fd, state=1;

    sem = sem_open("/mysem", O_CREAT, 0644, 1);
    if (sem == SEM_FAILED) {
        perror("sem_open failed");
        exit(EXIT_FAILURE);
    }
    fd = open("text.txt", O_CREAT | O_WRONLY | O_APPEND, 0644);
    if (fd == -1) {
        perror("open file failed");
        sem_close(sem);
        sem_unlink("/mysem");
        exit(EXIT_FAILURE);
    }
    printf("Нажите Enter для завершения работы\n");
    while (state) {
        sem_wait(sem);
        for (int i=0; i<10; i++) {
            cout<<"1";
            fflush(stdout);
            write(fd, "1", 1);
            sleep(1);
        }
        sem_post(sem);
        sleep(1);
        if (kbhit()) {
            int ch = getchar();
            if (ch == '\n') {
                printf("Клавиша Enter нажата, выходим из цикла.\n");
                state=0;
            }
        }
    }

    sem_close(sem);
    sem_unlink("/mysem");
    close(fd);
    printf("Программа завершена\n");
    return 0;
}