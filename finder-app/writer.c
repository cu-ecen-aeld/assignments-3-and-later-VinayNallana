#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int fd;
    openlog(NULL, 0, LOG_USER);

    if (argc != 3) {
        syslog(LOG_ERR, "Invalid number of arguments: %d", argc);
        closelog();
        return 1;
    }

    syslog(LOG_DEBUG, "Writing %s to %s", argv[2], argv[1]);

    fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        syslog(LOG_ERR, "Error opening file %s", argv[1]);
        closelog();
        return 1;
    }

    if (write(fd, argv[2], strlen(argv[2])) == -1) {
        syslog(LOG_ERR, "Error writing to file %s", argv[1]);
        close(fd);
        closelog();
        return 1;
    }

    close(fd);
    closelog();
    return 0;
}
