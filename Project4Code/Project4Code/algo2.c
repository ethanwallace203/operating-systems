#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>


#include "common.h"
#include "common_threads.h"
#include "zemaphore.h"

int philNum = 5;
pthread_t philosophers[20];
int eatCount[20];
Zem_t mutex;
int forkInUse[20];
int hungry[20];
Zem_t alertNeighbor[20];
int running = 1;

void tryToEat(int philosopherId){
    int left = philosopherId;
    int right = (philosopherId + 1)%philNum;
    if (hungry[philosopherId] == 1 && forkInUse[left] == 0 && forkInUse[right] == 0) {
        forkInUse[left] = 1;
        forkInUse[right] = 1;
        printf("philosopher %d picked up both forks\n", philosopherId);
        hungry[philosopherId] = 0;
        Zem_post(&alertNeighbor[philosopherId]);
    }    
}

void getForks(int philosopherId){
    Zem_wait(&mutex);
    hungry[philosopherId] = 1;
    tryToEat(philosopherId);
    Zem_post(&mutex);
    Zem_wait(&alertNeighbor[philosopherId]);
}

void putForks(int philosopherId){
    int left = philosopherId;
    int right = (philosopherId + 1)%philNum;
    int leftNeighbor = (philosopherId + philNum - 1) % philNum;
    int rightNeighbor = (philosopherId + 1) % philNum;
    Zem_wait(&mutex);
    forkInUse[left] = 0;
    forkInUse[right] = 0;
    printf("philosopher %d put down both forks\n", philosopherId);
    tryToEat(leftNeighbor);
    tryToEat(rightNeighbor);
    Zem_post(&mutex);
}

void *philosopher(void *arg) { 
    long long int value = (long long int) arg;
    int id = (int) value;

    while(running){
        printf("philosopher %d is thinking\n",id);
        if (id == 0) {
            sleep(8);
        } else {
            sleep(3);
        }
        getForks(id);
        printf("philosopher %d is eating\n", id);
        eatCount[id]++;
        sleep(1);
        putForks(id);
    }
    return NULL;
}

int main(int argc, char *argv[]){
    if (argc < 2){
        printf("not enough arguments\n");
        exit(-1);
    }
    philNum = atoi(argv[1]);
    if (philNum < 3 || philNum > 20){
        printf("philNum must be between 3 and 20\n");
        exit(-1);
    }
    Zem_init(&mutex, 1);
    for(int i = 0; i < philNum; ++i){
         Zem_init(&alertNeighbor[i], 0);
    }
    for (int i = 0; i < philNum; ++i){
        long long int me = i;
        Pthread_create(&philosophers[i], NULL, philosopher, (void *)me);
    }
    sleep(30);
    running = 0;
    for (int i = 0; i < philNum; ++i){
        Pthread_join(philosophers[i], NULL);
    }
    for (int i = 0; i < philNum; ++i){
        printf("philosopher %d eat count %d\n", i, eatCount[i]);
    }
 return 0;
}