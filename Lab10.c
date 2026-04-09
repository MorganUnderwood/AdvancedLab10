#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define count 500
#define max 10000

int numbers[count];

double divisor = 1000.00;

bool ready = false;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t data_ready = PTHREAD_COND_INITIALIZER;


void *generator(void *arg) {
	
	//srand of time(NULL) returns the epoch time in seconds. srand/rand are a set seed / require a set seed, but time(NULL) makes it almost truly random.
    srand(time(NULL));
    for (int i = 0; i < count; i++){ 
        numbers[i] = (rand() % max) + 1;
     }
	
	//allows the calculations thread to run after all random numbers generated.
    pthread_mutex_lock(&mutex);
    ready = true;
    pthread_cond_signal(&data_ready);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void *analyzer(void *arg) {
    pthread_mutex_lock(&mutex);
    while (ready == false){
        pthread_cond_wait(&data_ready, &mutex);
        
	}
    pthread_mutex_unlock(&mutex);

	//sums all the numbers of [i] and then divides by 1000 to make them decimal numbers.
    double sum = 0.00;
    for (int i = 0; i < count; i++){ 
		numbers[i] = numbers[i]/divisor;
        sum = sum + numbers[i];
       
       
	}
	
	//calculate the mean
    double mean = sum / count;

	//calculate the variance for standard deviation purporses.
    double variance = 0.0;
    for (int i = 0; i < count; i++) {
        double diff = numbers[i] - mean;
        variance += diff * diff;
	}
        
    //calculate the standard deviation.
    variance /= count;
    double stddev = sqrt(variance); 
	printf("The results from generating 500 numbers from 1-10 up to 3 decimals places are\n");
	printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
	printf("\n");
    printf("The Mean Calculation = %.3f\n", mean);
    printf("The Standard Deviation Calculation = %.3f\n", stddev);
    return NULL;
}

int main(void) {
    pthread_t gen_tid, ana_tid;

    pthread_create(&ana_tid, NULL, analyzer, NULL);
    pthread_create(&gen_tid, NULL, generator, NULL);

    pthread_join(gen_tid, NULL);
    pthread_join(ana_tid, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&data_ready);
    return 0;
}
