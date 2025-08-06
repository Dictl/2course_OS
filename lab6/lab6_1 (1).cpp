
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/select.h>
#include <iostream>
#include <sys/mman.h>
#include <signal.h>


int flag = 1;
sem_t *sem_read, *sem_write;
int shm_fd; //разделяемая память
char *shm_ptr; //локальный адрес
clock_t start, now;
pthread_t thread;

void out(int signo) {
    printf("\nПолучен сигнал %d\n", signo);
    flag = 0;
    sem_post(sem_write);
    pthread_join(thread, NULL);

    sem_close(sem_read);
    sem_unlink("/mysem_read");
    sem_close(sem_write);
    sem_unlink("/mysem_write");

    munmap(shm_ptr, 256);
    close(shm_fd);
    shm_unlink("/myshm");

    printf("Программа1 завершена\n");

    exit(0);

}

void *thread_func(void *arg){
    char result[256];
  while(flag){
     now = clock();
     double seconds = (double)(now - start) / CLOCKS_PER_SEC;

     snprintf(result, 256, "Время: %lf", seconds);
     printf("Функция: %s\n", result);
     strncpy(shm_ptr, result, 256);

     sem_post(sem_write);
     sem_wait(sem_read);
     sleep(1);
  }
    pthread_exit((void*)1);
}

int main(){
    printf("Программа 1 начала работу\n");
    std::cout<<getpid()<<std::endl;
    signal(SIGINT, out);
    start = clock();

    shm_fd=shm_open("/myshm",O_CREAT|O_RDWR,0666);
    if (shm_fd == -1) {
        perror("shm_open");
        exit(1);
    }

    if (ftruncate(shm_fd, 256) == -1) {//обрезание sh_fd
        perror("ftruncate");
        exit(1);
    }

    shm_ptr = (char *)mmap(NULL, 256, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);//отобр. на локальный адрем
    if (shm_ptr == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    sem_read = sem_open("/mysem_read", O_CREAT, 0644, 0);//созд. семафоров
    sem_write = sem_open("/mysem_write", O_CREAT, 0644, 1);
    if (sem_read == SEM_FAILED || sem_write == SEM_FAILED) {
        perror("sem_read failed");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&thread, NULL, thread_func, NULL) != 0) {//созд. потока
        perror("pthread_create");
        exit(1);
    }

    printf("Нажмите Enter для завершения\n");
    getchar();
    out(SIGTERM);
    return 0;
}