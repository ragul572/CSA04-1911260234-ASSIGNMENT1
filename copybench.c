#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
static int copy_file(const char *src,const char *dst,size_t cap) {
 int in=open(src,O_RDONLY); if(in<0){perror("open input");return -1;}
 int out=open(dst,O_WRONLY|O_CREAT|O_TRUNC,0644); if(out<0){perror("open output");close(in);return -1;}
 char *buf=malloc(cap); if(!buf){perror("malloc");close(in);close(out);return -1;}
 size_t reads=0; ssize_t n;
 while(1){ do { n=read(in,buf,cap); } while(n<0&&errno==EINTR); reads++; if(n<0){perror("read");free(buf);close(in);close(out);return -1;} if(n==0)break;
   ssize_t off=0; while(off<n){ssize_t w=write(out,buf+off,(size_t)(n-off)); if(w<0&&errno==EINTR)continue; if(w<0){perror("write");free(buf);close(in);close(out);return -1;} off+=w;}
 }
 printf("buffer %zu bytes: %zu read() calls\\n",cap,reads);
 free(buf); close(in); close(out); return 0;
}
int main(int argc,char **argv){
 const char *src=argc>1?argv[1]:"input_10000.bin";
 if(access(src,F_OK)!=0){int fd=open(src,O_WRONLY|O_CREAT|O_TRUNC,0644);if(fd<0){perror("create input");return 1;} char block[1000];memset(block,'H',sizeof block);for(int i=0;i<10;i++)if(write(fd,block,sizeof block)!=sizeof block){perror("seed");return 1;}close(fd);}
 const size_t sizes[]={1,512,4096}; for(size_t i=0;i<3;i++){char dst[64];snprintf(dst,sizeof dst,"copy_%zu.bin",sizes[i]);if(copy_file(src,dst,sizes[i])<0)return 1;} return 0;
}
