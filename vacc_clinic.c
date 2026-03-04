 /*
 * Your info here.
 */

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NUM_VIALS 30
#define SHOTS_PER_VIAL 6
#define NUM_CLIENTS (NUM_VIALS * SHOTS_PER_VIAL)
#define NUM_NURSES 10
#define NUM_STATIONS NUM_NURSES
#define NUM_REGISTRATIONS_SIMULTANEOUSLY 4

/* global variables */
int num_vials = NUM_VIALS;
int BUFFER[NUM_STATIONS];
int buffer_idx = 0;

sem_t mutex;
sem_t empty;
sem_t full;
sem_t stations[NUM_STATIONS];

/* global functions */

int get_rand_in_range(int lower, int upper) {
    return (rand() % (upper - lower + 1)) + lower;
}

char *time_str;
char *curr_time_s() {
    time_t t;
    time(&t);
    time_str = ctime(&t);
    // replace ending newline with end-of-string.
    time_str[strlen(time_str) - 1] = '\0';
    return time_str;
}

// lower and upper are in seconds.
int walk(int lower, int upper) {
    // TODO: fill in code here.  Use usleep() and get_rand_in_range() from above.
    int urand_walk = get_rand_in_range(lower, upper) * 1000000;
    usleep(urand_walk);
    return urand_walk;
}

    



// arg is the nurses station number.
void *nurse(void *arg) {
    long int id = (long int)arg;
    int walk_time;

    fprintf(stderr, "%s: nurse %ld started\n", curr_time_s(), id);
    while(num_vials > 0) {
        fprintf(stderr, "%s: nurse %ld walking to get a vial\n", curr_time_s(), id);
        walk_time = walk(1, 3);

        sem_wait(&mutex);
        if(num_vials == 0) {
            sem_post(&mutex);
            fprintf(stderr, "%s: nurse %ld found all vials are gone: exiting\n", curr_time_s(), id);
            pthread_exit(arg);
        }
        num_vials--;
        sem_post(&mutex);


        fprintf(stderr, "%s: nurse %ld got vial. Num vials left = %d\n", curr_time_s(), id, num_vials);
        walk(1, 3);
        for (int i = 0; i < 6; i++) {
            sem_wait(&empty);

            
            sem_wait(&mutex);

            BUFFER[buffer_idx] = id;
            fprintf(stderr, "%s: nurse %ld tells the waiting queue that she/he is available\n", curr_time_s(), id);
            
            buffer_idx = (buffer_idx + 1) % NUM_STATIONS;
            
            sem_post(&mutex);
            sem_post(&full);
            fprintf(stderr, "%s: nurse %ld waiting for a client to arrive.\n", curr_time_s(), id);
            sem_wait(&stations[id]);


            fprintf(stderr, "%s: nurse %ld sees client is ready. Giving shot now.\n", curr_time_s(), id);
            sleep(5);
            fprintf(stderr, "%s: nurse %ld gave client the shot\n", curr_time_s(), id);
        }
    }

    fprintf(stderr, "%s: nurse %ld is done\n", curr_time_s(), id);
    pthread_exit(arg);

}


void *client(void *arg) {
    long int id = (long int)arg;

    fprintf(stderr, "%s: client %ld has arrived and is walking to register\n",
            curr_time_s(), id);

    fprintf(stderr, "%s: client %ld leaves the clinic!\n", curr_time_s(), id);

    


    pthread_exit(NULL);
}

int main() {
    srand(time(0));

    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, NUM_STATIONS);
    sem_init(&full, 0, 0);

    for(int i = 0; i < NUM_STATIONS; i++){
       sem_init(&stations[i], 0, 0); 
    }
    

    pthread_exit(0);
}
