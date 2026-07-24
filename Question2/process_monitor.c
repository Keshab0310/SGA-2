#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <stdlib.h>

int main() {
    pid_t pid;

    for (int i = 0; i < 3; i++) {
        pid = fork();

        if (pid == 0) {
            printf("Child %d running...\n", getpid());

            if (i == 2)
                sleep(10);
            else
                sleep(2);

            printf("Child %d finished.\n", getpid());
            exit(0);
        }
    }

    int status;
    pid_t child;

    while ((child = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("Child %d terminated.\n", child);
    }

    sleep(5);

    printf("Sending SIGTERM to unresponsive processes.\n");
    kill(pid, SIGTERM);

    while (wait(NULL) > 0);

    return 0;
}