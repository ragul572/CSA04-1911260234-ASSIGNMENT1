#define _POSIX_C_SOURCE 200809L
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
int main(int argc,char **argv){if(argc!=3){fprintf(stderr,"usage: %s source destination\\n",argv[0]);return 2;}
 int in=open(argv[1],O_RDONLY);if(in<0){perror("open source");return 1;}struct stat st;if(fstat(in,&st)<0){perror("fstat");return 1;}if(st.st_size==0){fprintf(stderr,"empty file\\n");return 1;}
 size_t n=(size_t)st.st_size;void *m=mmap(NULL,n,PROT_READ,MAP_PRIVATE,in,0);if(m==MAP_FAILED){perror("mmap");return 1;}
 int out=open(argv[2],O_RDWR|O_CREAT|O_TRUNC,0644);if(out<0){perror("open destination");return 1;}if(ftruncate(out,(off_t)n)<0){perror("ftruncate");return 1;}
 void *d=mmap(NULL,n,PROT_WRITE,MAP_SHARED,out,0);if(d==MAP_FAILED){perror("mmap destination");return 1;}__builtin_memcpy(d,m,n);if(msync(d,n,MS_SYNC)<0){perror("msync");return 1;}
 munmap(m,n);munmap(d,n);close(in);close(out);printf("mmap copied %zu bytes\\n",n);return 0;}
