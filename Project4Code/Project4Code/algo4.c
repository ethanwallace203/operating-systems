#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>


#include "common.h"
#include "common_threads.h"
#include "zemaphore.h"

int philNum = 5;
Zem_t forks[20]; 
pthread_t philosophers[20];
int eatCount[20];
int rogueFork;

int tryTakeFork(int desiredFork){
    int got = 0;
    Mutex_lock(&forks[desiredFork].lock);    
    if (forks[desiredFork].value > 0){
        forks[desiredFork].value--;
        got = 1;
    }
    Mutex_unlock(&forks[desiredFork].lock);
    return got;
}

void getForks(int philosopherId){
    int left = philosopherId;
    int right = (philosopherId + 1)%philNum;
    if (philosopherId == 0){
        Zem_wait(&forks[left]);
        printf("Rogue %d picked up left fork\n", philosopherId);
        int found = 0;
        while (found == 0){
            for (int i = 1; i < philNum; i++){
                if (tryTakeFork(i) == 1){
                    rogueFork = i;
                    found = 1;
                    printf("Rogue %d picked up fork %d\n", 0, i);
                    break;
                }
            }
            if (found == 0){
                usleep(100000);
            }
        }
    } else {
        Zem_wait(&forks[left]);
        printf("philosopher %d picked up left fork\n", philosopherId);
        sleep(5);
        Zem_wait(&forks[right]);
        printf("philosopher %d picked up right fork\n", philosopherId);
    }
}

void putForks(int philosopherId){
    int left = philosopherId;
    int right = (philosopherId + 1)%philNum;
    if(philosopherId == 0){
       Zem_post(&forks[left]);
       printf("Rogue %d put down left fork\n", philosopherId);
       Zem_post(&forks[rogueFork]);
       printf("Rogue %d put down rogue fork %d\n", philosopherId, rogueFork); 
    } else {
        Zem_post(&forks[left]);
        printf("philosopher %d put down left fork\n", philosopherId);
        Zem_post(&forks[right]);
        printf("philosopher %d put down right fork\n", philosopherId);
    }
}

void *philosopher(void *arg) { 
    long long int value = (long long int) arg;
    int id = (int) value;

    for (int i = 0; i < 10; i++){
        printf("philosopher %d is thinking\n",id);
        sleep(3);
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
    for(int i = 0; i < philNum; ++i){
         Zem_init(&forks[i], 1);
    }
    for (int i = 0; i < philNum; ++i){
        long long int me = i;
        Pthread_create(&philosophers[i], NULL, philosopher, (void *)me);
    }
    for (int i = 0; i < philNum; ++i){
        Pthread_join(philosophers[i], NULL);
    }
    for (int i = 0; i < philNum; ++i){
        printf("philosopher %d eat count %d\n", i, eatCount[i]);
    }
 return 0;
}