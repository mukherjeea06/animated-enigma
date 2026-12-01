#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#include "common.h"
#include "common_threads.h"
#include "zemaphore.h"

// #define MAXN 20 //maximum number of forks can be 20

#define NUM_CUSTOMERS   10 //more customers than chairs?

int N; //number of waiting room chairs
int waiting = 0; //how many customers are sitting in the waiting room
Zem_t mutex; //protects waiting

//same structure as void child in littleOldWoman
void *customer(void *arg) { 
    long long int value = (long long int) arg;
    int id = (int) value;
    
    while(1)
    {
        
        sleep(2);
       
    }
   
    return NULL;
}

void *barber(void *arg) { 
    while(1)
    {
        
        // sleep(2);
       
    }
   
    return NULL;
}
int main(int argc, char *argv[]) {
    N = atoi(argv[1]); //number of chairs in the waiting room taken as command line arg
    //atoi: ascii to integer

    Zem_init(&mutex, 1);

    pthread_t barber_thread; //only 1 needed
    pthread_t customer_threads[NUM_CUSTOMERS]; //multiple customer threads.
    for (int i = 0; i < NUM_CUSTOMERS; ++i)
    {
        // pthread_t c;
        long long int me = i;
        Pthread_create(&customer_threads[i], NULL, customer, (void *)me);
    }
   
    sleep(10); //sleep for 10 secs
    printf("barbershop is sadly closed :(\n");
    return 0;
}
