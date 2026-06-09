/*--------------------------------------------------------------------

File: dp.c
Student name(s): Brenden Thambipillai
Student id(s): 300380770
Group no:  na

Description:  Double pipe program.  To pipe the output from the standard
          output to the standard input of two other processes.
          Usage:  dp  <cmd1> : <cmd2> : <cmd3>
          Output from process created with cmd1 is piped to
          processes created with cmd2 and cmd3

-------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
/* prototypes */
int doublePipe(char **,char **,char **);

/*--------------------------------------------------------------------

File: dp.c

Description: Main will parse the command line arguments into three arrays
         of strings one for each command to execv().
--------------------------------------------------------------------*/

int main(int argc, char *argv[])
{

   int i,j;         /*indexes into arrays */
   char *cmd1[10];  /*array for arguments of first command */
   char *cmd2[10];  /*array for arguments of second command */
   char *cmd3[10];  /*array for arguments of third command */
   if(argc == 1)
   {
     printf("Usage: dp <cmd1 arg...> : <cmd2 arg...> : <cmd3 arg....>\n");
     exit(1);
   }

   /* get the first command */
   for(i=1,j=0 ; i<argc ; i++,j++)
   {
      if(!strcmp(argv[i],":")) break; /* found first command */
      cmd1[j]=argv[i];
   }
   cmd1[j]=NULL;
   if(i == argc) /* missing : */
   {
      printf("Bad command syntax - only one command found\n");
      exit(1);
   }
   else i++;

   /* get the second command */
   for(j=0 ; i<argc ; i++,j++)
   {
      if(!strcmp(argv[i],":")) break; /* found second command */
      cmd2[j]=argv[i];
   }
   cmd2[j]=NULL;
   if(i == argc) /* missing : */
   {
      printf("Bad command syntax - only two commands found\n");
      exit(1);
   }
   else i++;

   /* get the third command */
   for(j=0 ; i<argc ; i++,j++) cmd3[j]=argv[i];
   cmd3[j]=NULL;
   if(j==0) /* no command after last : */
   {
      printf("Bad command syntax - missing third command\n");
      exit(1);
   }

   exit(doublePipe(cmd1,cmd2,cmd3));
}

/*--------------------------------------------------------------------------
  ----------------- You have to implement this function --------------------
  --------------------------------------------------------------------------
Function: doublePipe()

Description:  Starts three processes, one for each of cmd1, cmd2, and cmd3.
          The parent process will receive the output from cmd1 and
          copy the output to the other two processes.
-------------------------------------------------------------------------*/

int doublePipe(char **cmd1, char **cmd2, char **cmd3)
{
    int p1[2];   // cmd1 -> parent
    int p2[2];   // parent -> cmd2
    int p3[2];   // parent -> cmd3

    pid_t c1, c2, c3;

    if (pipe(p1) == -1) { 
    	perror("pipe"); return 1; 
    	}
    if (pipe(p2) == -1) { 
    	perror("pipe"); 
    	return 1; 
    	}
    if (pipe(p3) == -1) { 
    	perror("pipe"); 
    	return 1; 
    	}

    /* ---- child 1: program1 ---- */
    if ((c1 = fork()) == 0) {
        dup2(p1[1], STDOUT_FILENO);

        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);
        close(p3[0]); close(p3[1]);

        execvp(cmd1[0], cmd1);
        perror("execvp cmd1");
        exit(1);
    }

    /* ---- child 2: program2 ---- */
    if ((c2 = fork()) == 0) {
        dup2(p2[0], STDIN_FILENO);

        close(p2[0]); close(p2[1]);
        close(p1[0]); close(p1[1]);
        close(p3[0]); close(p3[1]);

        execvp(cmd2[0], cmd2);
        perror("execvp cmd2");
        exit(1);
    }

    /* ---- child 3: program3 ---- */
    if ((c3 = fork()) == 0) {
        dup2(p3[0], STDIN_FILENO);

        close(p3[0]); close(p3[1]);
        close(p1[0]); close(p1[1]);
        close(p2[0]); close(p2[1]);

        execvp(cmd3[0], cmd3);
        perror("execvp cmd3");
        exit(1);
    }

    /* ---- parent ---- */
    close(p1[1]);   // read only
    close(p2[0]);   // write only
    close(p3[0]);   // write only

    char buffer[1024];
    ssize_t n;

    while ((n = read(p1[0], buffer, sizeof(buffer))) > 0) {
        write(p2[1], buffer, n);
        write(p3[1], buffer, n);
    }

    close(p1[0]);
    close(p2[1]);
    close(p3[1]);

    waitpid(c1, NULL, 0);
    waitpid(c2, NULL, 0);
    waitpid(c3, NULL, 0);

    return 0;
}
