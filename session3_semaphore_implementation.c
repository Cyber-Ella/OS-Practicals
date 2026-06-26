#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>


sem_t sem; // Counting semaphore

void* access_resource(void* arg){
   sem_wait(&sem);
   printf("Thread %ld entering critical session.\n", (long)arg);
   // Simulate some work
   sleep(1);
   printf("Thread %ld leaving critical session.\n", (long)arg);
   sem_post(&sem);
   return NULL;
}

int main(){
   pthread_t threads[5];
   sem_init(&sem, 0, 3); // Allow up to 3 thread at once
   
   for(long i = 0; i < 5; i++){
      pthread_create(&threads[i], NULL, access_resource, (void*)i);
   }
   for(int i = 0; i < 5; i++)
      pthread_join(threads[i], NULL);
      sem_destroy(&sem);
      return 0;
}