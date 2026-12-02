#define _GNU_SOURCE     /* must come first: enables clone(), gettid(), etc. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>     /* fork, getpid, close, chdir */
#include <fcntl.h>      /* open, fcntl */
#include <sched.h>      /* clone, CLONE_* */
#include <sys/types.h>  /* pid_t */
#include <sys/wait.h>   /* waitpid */
#include <pthread.h>

int counter = 0;

int main(){
	pid_t p = fork();

	if (p < 0){
	printf("Failed");
	}
	else if(p == 0){
	counter = 42;
	printf("counter : %d , pid : %d",counter,getpid());
	}
	else{
	waitpid(p,NULL,0);
	printf("counter : %d , pid : %d",counter,getpid());

	}
}
