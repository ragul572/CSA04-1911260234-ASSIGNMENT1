#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#define N 1000
static void *worker(void *p){(void)p;return NULL;}
static double seconds(struct timespec a,struct timespec b){return (b.tv_sec-a.tv_sec)+(b.tv_nsec-a.tv_nsec)/1e9;}
int main(void){struct timespec a,b; int made=0;clock_gettime(CLOCK_MONOTONIC,&a);
 for(int i=0;i<N;i++){pid_t p=fork();if(p<0){perror("fork");break;}if(p==0)_exit(0);made++;}
 for(int i=0;i<made;i++){int st;while(wait(&st)<0){} }
 clock_gettime(CLOCK_MONOTONIC,&b);printf("fork+wait: %d processes in %.6f seconds\\n",made,seconds(a,b));
 pthread_t *t=calloc(N,sizeof *t);if(!t)return 1;int tm=0;clock_gettime(CLOCK_MONOTONIC,&a);
 for(int i=0;i<N;i++){int e=pthread_create(&t[i],NULL,worker,NULL);if(e){fprintf(stderr,"pthread_create: %d\\n",e);break;}tm++;}
 for(int i=0;i<tm;i++){ pthread_join(t[i],NULL); }
 clock_gettime(CLOCK_MONOTONIC,&b);
 printf("pthread create+join: %d threads in %.6f seconds\\n",tm,seconds(a,b));free(t);return 0;}
