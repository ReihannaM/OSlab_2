#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // fork, getpid, getppid, sleep
#include <sys/wait.h> // wait
#include <time.h>     // time

void child_process();

// parent process
int main() {
    int pid;
    int i;

    for (i = 0; i < 2; i++) {
        pid = fork(); // create child
        if (pid == 0) {
            // child runs here
            child_process();
        } else if (pid < 0) {
            // error forking
            perror("fork failed");
            exit(1);
        }
    }

    // parent waits for both children
    for (i = 0; i < 2; i++) {
        int status;
        int completed_pid = wait(&status);
        printf("Child Pid: %d has completed with exit status: %d\n",
               completed_pid, WEXITSTATUS(status));
    }

    return 0;
}

// run one child process
void child_process() {
    int pid = getpid();
    int parent_pid = getppid();

    // seed RNG uniquely with time and pid
    srand(time(NULL) ^ pid);

    int n = 1 + (rand() % 30); // loop up to 30 times
    for (int i = 0; i < n; i++) {
        int t = 1 + (rand() % 10); // sleep time 1–10 seconds
        printf("Child Pid: %d is going to sleep for %d seconds!\n", pid, t);
        sleep(t);
        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n",
               pid, parent_pid);
    }
    exit(0);
}

