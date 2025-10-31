#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define N 5

sem_t chopstick[N];
pthread_t philosopher[N];

void *philosopher_func(void *num) {
    int id = *(int *)num;

    printf("Philosopher %d is thinking\n", id);
    sem_wait(&chopstick[id]);
    sem_wait(&chopstick[(id + 1) % N]);

    printf("Philosopher %d is eating\n", id);

    sem_post(&chopstick[id]);
    sem_post(&chopstick[(id + 1) % N]);

    printf("Philosopher %d finished eating\n", id);
    return NULL;
}

int main() {
    int i, id[N];

    for (i = 0; i < N; i++)
        sem_init(&chopstick[i], 0, 1);

    for (i = 0; i < N; i++) {
        id[i] = i;
        pthread_create(&philosopher[i], NULL, philosopher_func, &id[i]);
    }

    for (i = 0; i < N; i++)
        pthread_join(philosopher[i], NULL);

    for (i = 0; i < N; i++)
        sem_destroy(&chopstick[i]);

    return 0;
}
