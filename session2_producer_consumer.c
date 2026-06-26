#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
sem_t mutex, empty, full;

void* producer(void* arg){
   for(int i = 0; i < 10; i++){
      sem_wait(&empty);
      sem_wait(&mutex);

      //Add item to buffer
      buffer[i % BUFFER_SIZE] = i;
      printf("Produced: %d\n", i);
      sem_post(&mutex);
      sem_post(&full);
      sleep(1); ///Stimulate Work
   } 
   return NULL;
}

void* consumer(void* arg){
   for(int i = 0; i < 10; i++){
      sem_wait(&full);
      sem_wait(&mutex);

      //Remove item from buffer
      int item = buffer[i % BUFFER_SIZE];
      printf("Consumed: %d\n", item);

      sem_post(&mutex);
      sem_post(&empty);
      sleep(2); ///Stimulate wlower consumer
   } 
   return NULL;
}

int main(){
   pthread_t p,c;
   sem_init(&mutex, 0, 1);
   sem_init(&empty, 0, BUFFER_SIZE);
   sem_init(&full, 0, 0);

   pthread_create(&p, NULL, producer, NULL);
   pthread_create(&c, NULL, consumer, NULL);

   pthread_join(p, NULL);
   pthread_join(c, NULL);

   sem_destroy(&mutex);
   sem_destroy(&empty);
   sem_destroy(&full);
   return 0;
}