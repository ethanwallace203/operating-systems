#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#include "common.h"
#include "common_threads.h"
#include "zemaphore.h"
#include <time.h>

int chairs;
int waiting = 0;
int served = 0;
int turnedAway = 0;
Zem_t mutex;
Zem_t customerReady;
Zem_t barberReady;
Zem_t cutDone;
pthread_t customers[100];
pthread_t barberDude;

void *barber(void *arg) {
    while(1){
        printf("barber is waiting for a customer\n");
        Zem_wait(&customerReady);
        Zem_wait(&mutex);
        waiting--;
        Zem_post(&mutex);
        Zem_post(&barberReady);
        printf("barber is cutting hair\n");
        sleep(2);
        Zem_post(&cutDone);
    }
}

void *customer(void *arg){
    long long int value = (long long int) arg;
    int id = (int) value;

    sleep(rand() % 5);
    printf("customer %d arrived\n", id);
    Zem_wait(&mutex);
    if(waiting < chairs) {
        waiting++;
        printf("customer %d is waiting %d people waiting\n", id, waiting);
        Zem_post(&mutex);
        Zem_post(&customerReady);
        Zem_wait(&barberReady);
        printf("customer %d is getting a haircut\n", id);
        Zem_wait(&cutDone);
        Zem_wait(&mutex);
        served++;
        Zem_post(&mutex);
        printf("customer %d leaves with a haircut\n", id);
    } else {
        turnedAway++;
        Zem_post(&mutex);
        printf("customer %d leaves, shop full\n", id);
    }
    return NULL;
}

int main(int argc, char *argv[]){
    if (argc < 2){
        printf("not enough arguments\n");
        exit(-1);
    }
    chairs = atoi(argv[1]);
    if (chairs > 50 || chairs < 1){
        printf("chairs must be between 1 and 50\n");
        exit(-1);
    } 
    int numCustomers = chairs * 2;
    Zem_init(&mutex, 1);
    Zem_init(&customerReady, 0);
    Zem_init(&barberReady, 0);
    Zem_init(&cutDone, 0);
    srand(time(NULL));
    Pthread_create(&barberDude, NULL, barber, NULL);
    for (int i = 0; i < numCustomers; i++){
        long long int me = i;
        Pthread_create(&customers[i], NULL, customer, (void *)me);
    }
    for (int i = 0; i < numCustomers; i++){
        Pthread_join(customers[i], NULL);
    }
    printf("served: %d, turned away: %d, num customers: %d\n", served, turnedAway, numCustomers);
    return 0;
}