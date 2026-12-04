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
Zem_t customers; //for "a customer is waiting"
Zem_t in_chair; //when cust is "sitting in the chair"
Zem_t barber_ready; // when "barber is ready for you"
Zem_t haircut_done; //haircut is finished


//same structure as void child in littleOldWoman
void *customer(void *arg) { 
    long long int value = (long long int) arg;
    int id = (int) value;
    
    while(1)
    {
        // sleep(10);
        sleep(3 + id); //varied the arrival time to give barber a chance to sleep: overworked :/
        printf("customer %d arrives\n", id);

        Zem_wait(&mutex);
        if (waiting == N){ //WAITING ROOM FULL
            Zem_post(&mutex); //release the lock before leaving?
            printf("customer %d realized waiting room was full, leaves\n", id);
            continue; //go back to the top of the loop
        }
        waiting++; 
        Zem_post(&mutex);
        printf("customer %d sits in the waiting room\n", id);


        Zem_post(&customers); //wakes up the barber to tell them a customer has arrived
        Zem_wait(&barber_ready); //wait to be called by the barber
        Zem_post(&in_chair); //sits in the chair for a haircut
        printf("customer %d is getting a haircut wohooo\n", id);
        // sleep(1); //haircut timeeeee

        Zem_wait(&haircut_done); //done with the haircut
        printf("customer %d leaves with a brand new haircut\n", id);


        sleep(2);

       
    }
   
    return NULL;
}

void *barber(void *arg) { 
    while(1)
    {
        
        // sleep(2);
        printf("barber is waiting for a customer\n");
        Zem_wait(&customers); //sleeping here forevermore if nobody is waiting

        Zem_wait(&mutex);
        waiting--; //that customer leaves the waiting room
        Zem_post(&mutex);

        Zem_post(&barber_ready); //ready for the customer to come to the chair
        Zem_wait(&in_chair); //wait until they are literally sitting in the chair

        printf("barber is cutting hair\n");
        sleep(2); //time for haircut!

        printf("barber is done\n");
        Zem_post(&haircut_done); //haircut is done and finished
       
    }
   
    return NULL;
}
int main(int argc, char *argv[]) {
    N = atoi(argv[1]); //number of chairs in the waiting room taken as command line arg
    //atoi: ascii to integer

    Zem_init(&mutex, 1);
    Zem_init(&barber_ready, 0);
    Zem_init(&in_chair, 0);
    Zem_init(&haircut_done, 0);
    Zem_init(&customers, 0);

    pthread_t barber_thread; //only 1 needed - 1 barber!
    pthread_t customer_threads[NUM_CUSTOMERS]; //multiple customer threads.
    
    //customer threads!
    for (int i = 0; i < NUM_CUSTOMERS; ++i)
    {
        // pthread_t c;
        long long int me = i;
        Pthread_create(&customer_threads[i], NULL, customer, (void *)me);
    }
    
    //barber thread
    Pthread_create(&barber_thread, NULL, barber, NULL);

    sleep(10); //sleep for 10 secs
    printf("barbershop is sadly closed :(\n");
    return 0;
}
