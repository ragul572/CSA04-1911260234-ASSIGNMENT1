#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
int main(void) {
    const char *msg = "Smart hospital syscall demonstration\\n";
    int fd = open("task05_output.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }
    size_t left = strlen(msg); const char *p = msg;
    while (left) { ssize_t n = write(fd,p,left); if(n<0){perror("write");close(fd);return 1;} p+=n; left-=(size_t)n; }
    if (close(fd)<0) { perror("close"); return 1; }
    fd=open("task05_output.txt",O_RDONLY); if(fd<0){perror("open read");return 1;}
    char buf[128]; ssize_t n; while((n=read(fd,buf,sizeof buf))>0) { if(write(STDOUT_FILENO,buf,(size_t)n)<0){perror("stdout write");return 1;} }
    if(n<0){perror("read");close(fd);return 1;} close(fd); return 0;
}
