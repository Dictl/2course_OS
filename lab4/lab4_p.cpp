#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

using namespace std;
extern char **environ;
int main(const int argc, char *argv[]) {

    cout<<"Родительский процесс:"<<" PID ="<<getpid()<<" PPID ="<<getppid()<<endl;
    const char *child_program = "./lab4_d";

    pid_t	pid	=	fork();
    if (pid == -1) {
        perror("fork");
    }else if (pid == 0) {
        execve(child_program, argv, environ);
        perror("execve");
        _exit(EXIT_FAILURE);
    }else {
        int status;
        while (waitpid(pid, &status, WNOHANG) == 0) {
            cout << "ждем" << endl;
            sleep(1);
        }
        //коды родительского процесса;
    }

}