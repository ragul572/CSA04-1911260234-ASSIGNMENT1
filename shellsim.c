#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
static int run_job(int job){
 printf("shell: running job %d\\n",job); fflush(stdout);
 pid_t pid=fork(); if(pid<0){perror("fork");return -1;}
 if(pid==0){ if(job==1) execlp("sh","sh","-c","printf '42\\n'",(char*)NULL);
             else execlp("sh","sh","-c","exit 3",(char*)NULL);
             perror("execlp"); _exit(127); }
 int status; while(waitpid(pid,&status,0)<0){if(errno==EINTR)continue;perror("waitpid");return -1;}
 int code=WIFEXITED(status)?WEXITSTATUS(status):128+(WIFSIGNALED(status)?WTERMSIG(status):0);
 printf("job %d exit status %d\\n",job,code); return code;
}
int main(void){if(run_job(1)<0)return 1;if(run_job(2)<0)return 1;return 0;}
