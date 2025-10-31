#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5   // Size of buffer

int buffer[BUFFER_SIZE];
int in = 0;   // Next free position
int out = 0;  // Next full position

sem_t empty;  // Counts empty slots
sem_t full;   // Counts full slots
pthread_mutex_t mutex;

// Function to simulate producing an item
void *producer(void *arg) {
    int item;
    for (int i = 1; i <= 10; i++) {
        item = i; // Produce an item
        sem_wait(&empty);              // Wait for empty slot
        pthread_mutex_lock(&mutex);    // Enter critical section

        buffer[in] = item;
        printf("Producer produced item %d\n", item);
        in = (in + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);  // Leave critical section
        sem_post(&full);               // Signal that an item is available

        sleep(1);
    }
    pthread_exit(NULL);
}

// Function to simulate consuming an item
void *consumer(void *arg) {
    int item;
    for (int i = 1; i <= 10; i++) {
        sem_wait(&full);               // Wait for filled slot
        pthread_mutex_lock(&mutex);    // Enter critical section

        item = buffer[out];
        printf("Consumer consumed item %d\n", item);
        out = (out + 1) % BUFFER_SIZE;

        pthread_mutex_unlock(&mutex);  // Leave critical section
        sem_post(&empty);              // Signal that a slot is free

        sleep(2);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize semaphores and mutex
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create producer and consumer threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Destroy semaphores and mutex
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("\nSimulation completed successfully.\n");
    return 0;
}
