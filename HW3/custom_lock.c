#include <pthread.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <sys/time.h>
#include <stdint.h>
#include <time.h>
#define Num_Points 500000000
#define Num_Threads 16
clock_t start, end;

int Total_Hits = 0 ;


void *Compute (void *Count) ;
pthread_t ThreadID[Num_Threads] ;
int main(){ 
    // clock to track time
    start = clock();
    int ret ;
    int i ;
    double pi ;
    int *thread_results[Num_Threads];
    for (i = 0; i < Num_Threads ; i++)
    {
    ret = pthread_create(&ThreadID[i], NULL, Compute, (void *)NULL) ;
    }
    for(i = 0 ; i < Num_Threads ; i++)
    pthread_join(ThreadID[i], (void **)&thread_results[i]) ; // Results of threads stored in thread_results
    // compute and print out pi.
    printf("Total Threads = %d \n", Num_Threads) ;
    for(i = 0 ; i < Num_Threads ; i++) {
        Total_Hits += *thread_results[i]; // add  results from each thread
        free(thread_results[i]); // Free allocated memory
    }
    pi = 4.0 * (double) Total_Hits / (double) Num_Points ;
    printf("Pi = %f \n", pi) ;

    end = clock();
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", cpu_time_used);
    return 0 ;
    }

void *Compute(void *arg){ 

    int Thread_Total_Hits = 0;
    int count = Num_Points / Num_Threads ;
    int Local_Hits = 0;
    int i;
    //creating a different seed for each thread 
    uintptr_t tid = (uintptr_t)pthread_self();
    time_t t = time(NULL);
    unsigned int seedp = (unsigned int)(t ^ (tid >> 16) ^ (tid & 0xFFFF)); // per-thread seed 
    double x,y,z ;
    for(i=0; i < count ; i++){
        y = (double) rand_r(&seedp)/RAND_MAX *2 - 1 ; x = (double) rand_r(&seedp)/RAND_MAX *2 - 1 ;
        z = ((x*x) + (y*y)) ;
        if (z <= 1)
        ++Local_Hits ;
        }


    int *result = malloc(sizeof(int));
    *result = Local_Hits;
    return (void *)result;  // Return address to pinteters
}