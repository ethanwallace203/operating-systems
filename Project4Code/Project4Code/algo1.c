#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>


#include "common.h"
#include "common_threads.h"
#include "zemaphore.h"

int philNum = 5;
Zem_t forks[philNum]; 
pthread_t forks[philNum];


void *philosopher(void *arg) { 
    long long int value = (long long int) arg;
    int id = (int) value;

    while(1){
        printf("philosopher is thinking: %d\n",id);
        sleep(3);
        getForks(id);
        printf("philosopher is eating: %d\n", id);
        putForks(id);
    }
    return NULL
}

int getFork(int positionId){
    Zem_wait(&positionId);
}

int putFork(int positionId){
    Zem_post(&positionId);
}

int main(){
    for(int i = 0; i < philNum; ++i){
         Zem_init(&forks[philNum], 1)
    }
    for (int i = 0; i < philNum; ++i){
        pthread_t c;
        long long int me = i;
        Pthread_create(&c, NULL, child, (void *)me);
    }
 return 0   
}