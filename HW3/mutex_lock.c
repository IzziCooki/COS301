#include <pthread.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <sys/time.h>
#include <stdint.h>
#include <time.h>
#define Num_Points 500000000
#define Num_Threads 8
clock_t start, end;

int Total_Hits = 0 ;
int lock = 0 ;
pthread_mutex_t My_Mutex ;
void *Compute (void *Count) ;
pthread_t ThreadID[Num_Threads] ;
int main(){ 
    // clock to track time
    start = clock();
    int ret ;
    int i ;
    double pi ;
    pthread_mutex_init(&My_Mutex, NULL) ;
    for (i = 0; i < Num_Threads ; i++)
    {
    ret = pthread_create(&ThreadID[i], NULL, Compute, (void *) NULL) ;
    }
    for(i = 0 ; i < Num_Threads ; i++)
    pthread_join(ThreadID[i], NULL) ;
    //compute and print out pi.
    // 4 * (number in circle / total number of points)
    printf("Total Threads = %d \n", Num_Threads) ;
    pi = 4.0 * (double) Total_Hits / (double) Num_Points ;
    printf("Pi = %f \n", pi) ;
    pthread_mutex_destroy(&My_Mutex) ;
    end = clock();
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", cpu_time_used);
    return 0 ;
    }

void *Compute(void *arg){ 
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

    //entry section
    pthread_mutex_lock(&My_Mutex) ;
    Total_Hits += Local_Hits; //total hits is shared must protect
    //exit section 
    pthread_mutex_unlock(&My_Mutex) ;
    return NULL ;
}