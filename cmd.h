#ifndef CMD_H_
#define CMD_H_

#include <errno.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "darr.h"

typedef struct {
  const char **array;
  u64 count;
  u64 reserved;
} Cmd;

typedef struct {
  int *fdin;
  int *fdout;
  int *fderr;
} Redirect;

VMT_DEF void cmd_add(Cmd *cmd, ...);
VMT_DEF void display_cmd(const Cmd *cmd);

VMT_DEF bool run_cmd(Cmd *cmd, Redirect redirect, bool display);
VMT_DEF bool run_cmd_function(Cmd *cmd, Redirect redirect, bool display);

#endif /* CMD_H_ */

#ifdef CMD_IMPLEMENTATION

VMT_DEF void cmd_add(Cmd *cmd, ...) {
  const char *arg;
  va_list args;
  va_start(args, cmd);
  do {
    arg = va_arg(args, const char *);
    if (arg) darr_dynarr_insert(cmd, arg);
  } while (arg);
  va_end(args);
}

VMT_DEF void display_cmd(const Cmd *cmd) {
  u64 i;
  printf("[CMD] ");
  for (i = 0; i < cmd->count; i++) {
    const char *command = cmd->array[i];
    if (command == NULL) continue;
    printf("%s ", command);
  }
  putchar(10);
}

VMT_DEF bool run_cmd(Cmd *cmd, Redirect redirect, bool display) {
  bool success;
  assert(cmd != NULL);
  assert(cmd->array != NULL);
  darr_dynarr_insert(cmd, NULL);
  success = run_cmd_function(cmd, redirect, display);
  cmd->count = 0;
  return success;
}

VMT_DEF bool run_cmd_function(Cmd *cmd, Redirect redirect, bool display) {
  pid_t cpid;
  if (display) display_cmd(cmd);
  cpid = fork();
  if (cpid < 0) {
    fprintf(stderr, "[ERROR]: Could not fork child process\n");
    return false;
  }

  if (cpid == 0) {
    if (redirect.fdin) {
      if (dup2(*redirect.fdin, STDIN_FILENO) < 0) {
        fprintf(stderr, "[ERROR] Could not setup stdin for child process\n");
        exit(1);
      }
    }

    if (redirect.fdout) {
      if (dup2(*redirect.fdout, STDOUT_FILENO) < 0) {
        fprintf(stderr, "[ERROR] Could not setup stdout for child process\n");
        exit(1);
      }
    }

    if (redirect.fderr) {
      if (dup2(*redirect.fderr, STDERR_FILENO) < 0) {
        fprintf(stderr, "[ERROR] Could not setup stderr for child process\n");
        exit(1);
      }
    }

    if (execvp(cmd->array[0], (char *const *)cmd->array) < 0) {
      fprintf(stderr, "ERROR: Could not exec child process for %s\n", cmd->array[0]);
      return false;
    }
  }

  for (;;) {
    int wstatus = 0;
    if (waitpid(cpid, &wstatus, 0) < 0) {
      fprintf(stderr, "could not wait on command (pid %d)", cpid);
      return false;
    }

    if (WIFEXITED(wstatus)) {
      int exit_status = WEXITSTATUS(wstatus);
      if (exit_status != 0) {
        fprintf(stderr, "command exited with exit code %d", exit_status);
        return false;
      }

      break;
    }

    if (WIFSIGNALED(wstatus)) {
      fprintf(stderr, "command process was terminated by signal %d", WTERMSIG(wstatus));
      return false;
    }
  }

  if (redirect.fdin) {
    close(*redirect.fdin);
    *redirect.fdin = -1;
  }
  if (redirect.fdout) {
    close(*redirect.fdout);
    *redirect.fdout = -1;
  }
  if (redirect.fderr) {
    close(*redirect.fderr);
    *redirect.fderr = -1;
  }

  return true;
}

#endif /* CMD_IMPLEMENTATION */
