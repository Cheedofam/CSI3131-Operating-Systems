/*--------------------------------------------------------------------------
File: mon2.c

Description: This program creates a process to run the program identified
             on the commande line.  It will then start procmon in another
	     process to monitor the change in the state of the first process.
	     After 20 seconds, signals are sent to the processes to terminate
	     them.

	     Also a third process is created to run the program filter.  
	     A pipe is created between the procmon process and the filter
	     process so that the standard output from procmon is sent to
	     the standard input of the filter process.
--------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>

int main(int argc, char **argv){
    char *program;
    pid_t pidM, pidProcmon, pidFilter;
    int fd[2];
    char buf[20];

    if (argc != 2) {
        printf(
            "Usage: mon2 fileName\n"
            " where fileName is an executable file.\n"
        );
        exit(-1);
    } else
        program = argv[1];

    /* Step 1: Create process to run the program M */
    pidM = fork();
    if (pidM < 0) {
        perror("fork failed for program M");
        exit(-1);
    }
    if (pidM == 0) {
        execl(program, program, NULL);
        perror("execl failed for program M");
        exit(-1);
    }

    /* Step 2: Create the pipe (procmon stdout -> filter stdin) */
    if (pipe(fd) < 0) {
        perror("pipe failed");
        exit(-1);
    }

    /* Convert PID to string for procmon argument */
    sprintf(buf, "%d", pidM);

    /* Step 3: Create process to run filter */
    pidFilter = fork();
    if (pidFilter < 0) {
        perror("fork failed for filter");
        exit(-1);
    }
    if (pidFilter == 0) {
        dup2(fd[0], 0);   /* pipe read end becomes stdin */
        close(fd[0]);
        close(fd[1]);
        execl("./filter", "filter", NULL);
        perror("execl failed for filter");
        exit(-1);
    }

    /* Step 4: Create process to run procmon */
    pidProcmon = fork();
    if (pidProcmon < 0) {
        perror("fork failed for procmon");
        exit(-1);
    }
    if (pidProcmon == 0) {
        dup2(fd[1], 1);   /* pipe write end becomes stdout */
        close(fd[1]);
        close(fd[0]);
        execl("./procmon", "procmon", buf, NULL);
        perror("execl failed for procmon");
        exit(-1);
    }

    /* Step 5: Parent closes its copies of the pipe */
    close(fd[0]);
    close(fd[1]);

    /* Step 6: Let things run for 20 seconds */
    sleep(20);

    /* Step 7: Terminate all child processes */
    kill(pidM, SIGTERM);
    sleep(2);
    kill(pidProcmon, SIGTERM);
    kill(pidFilter, SIGTERM);

    return 0;  /* All done */
}



