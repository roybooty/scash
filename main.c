#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LENGTH 256
#define MAX_ARGS 10

int main()
{
  char line[MAX_LENGTH];
  size_t len = 0;
  char *sItem;
  char *args[MAX_ARGS + 1];
  int status;

  pid_t ppid = getpid();
  while (1)
  {
    printf("SafwanShell>");
    if (!fgets(line, MAX_LENGTH, stdin))
    {
      if (feof(stdin))
      {
        printf("\nExit\n");
        exit(0);
      }
      else
      {
        perror("fgets error");
        continue;
      }
    };
    line[strcspn(line, "\n")] = 0;
    int i = 0;
    sItem = strtok(line, " ");
    if(sItem == NULL) continue;
    while (sItem != NULL && i < MAX_ARGS)
    {
      args[i] = sItem;
      sItem = strtok(NULL, " ");
      i++;
    }
    args[i] = NULL;
    if(strcmp(args[0], "exit") == 0){
      exit(0);
    }
    if(strcmp(args[0], "cd") == 0){
      chdir(args[1]);
      continue;
    }
    pid_t pid = fork();
    if (pid < 0)
    {
      perror("fork failed");
      exit(1);
    }
    else if (pid == 0)
    {
      execvp(args[0], args);
      perror("execvp error");
      exit(1);
    }
    else
    {
      waitpid(pid, &status, 0);
    }
  }

  if (line)
  {
    free(line);
  }
  
  return 0;
}
