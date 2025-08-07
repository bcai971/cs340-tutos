#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10
#define COOKIES_INITIAL 1000
#define COOKIES_PER_THREAD 150

int cookies_left = COOKIES_INITIAL;
int *cookies_left_ptr = &cookies_left;
int **cookies_left_dbl_ptr = &cookies_left_ptr;

// TODO: Declare a mutex here, type: pthread_mutex_t
pthread_mutex_t lock;

void* sell_cookies(void* arg);

int main() {
    pthread_t threads[NUM_THREADS]; // [0,1,2,3,4,5,6,7,8,9,10]

    // TODO: Initialize the mutex
    pthread_mutex_init(&lock, NULL);


    for (int thread_id = 0; thread_id < NUM_THREADS; ++thread_id) {
        pthread_create(&threads[thread_id],NULL,sell_cookies, NULL);
    }

    for (int thread_id = 0; thread_id < NUM_THREADS; ++thread_id) {
        // TODO: Wait for all threads to finish by calling pthread_join() for each thread.
        pthread_join(threads[thread_id], NULL);
    }

    // TODO: Destroy the mutex
    pthread_mutex_destroy(&lock);

    printf("Cookies left: %d (Expected >= 0)\n", cookies_left);
    return 0;
}

void* sell_cookies(void* arg) {
    for (int cookies_sold = 0; cookies_sold < COOKIES_PER_THREAD; ++cookies_sold) {
        // TODO: Lock the mutex
        pthread_mutex_lock(&lock);

        if (cookies_left > 0) {
            cookies_left--;  // Protect this with the mutex
        }

        // TODO: Unlock the mutex
        pthread_mutex_unlock(&lock);
    }
    printf("Thread %lu finished. Cookies left: %d\n", pthread_self(), cookies_left);
    return NULL;
}