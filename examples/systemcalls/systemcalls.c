#include "systemcalls.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdarg.h>

/**
 * @param cmd the command to execute with system()
 * @return true if the command in @param cmd was executed
 *   successfully using the system() call, false if an error occurred
 */
bool do_system(const char *cmd)
{
    fflush(stdout);
    int result = system(cmd);
    return (result == 0);
}

/**
 * @param count -The numbers of variables passed to the function. The variables are command to 
 *   followed by arguments to pass to the command
 * @param ... - A list of 1 or more arguments after the @param count argument.
 * @return true if the command @param ... with arguments @param arguments were executed success
 */
bool do_exec(int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    int i;
    
    for(i = 0; i < count; i++) {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;
    
    fflush(stdout);
    pid_t pid = fork();
    
    if (pid < 0) {
        va_end(args);
        return false;
    }
    
    if (pid == 0) {  // Child process
        execv(command[0], command);
        exit(127);  // Only returns if execv fails
    } else {         // Parent process
        int status;
        waitpid(pid, &status, 0);
        va_end(args);
        return WIFEXITED(status) && WEXITSTATUS(status) == 0;
    }
}

/**
 * @param outputfile - The full path to the file to write with command output.
 * All other parameters, see do_exec above
 */
bool do_exec_redirect(const char *outputfile, int count, ...)
{
    va_list args;
    va_start(args, count);
    char * command[count+1];
    int i;
    
    for(i = 0; i < count; i++) {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;
    
    fflush(stdout);
    pid_t pid = fork();
    
    if (pid < 0) {
        va_end(args);
        return false;
    }
    
    if (pid == 0) {  // Child process
        int fd = open(outputfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            exit(1);
        }
        
        dup2(fd, STDOUT_FILENO);
        close(fd);
        
        execv(command[0], command);
        exit(127);  // Only returns if execv fails
    } else {         // Parent process
        int status;
        waitpid(pid, &status, 0);
        va_end(args);
        return WIFEXITED(status) && WEXITSTATUS(status) == 0;
    }
}
