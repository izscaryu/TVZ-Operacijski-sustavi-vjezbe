#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <assert.h>

#define SIZE 100

int mjesto[SIZE] = {};
pthread_mutex_t mutex[SIZE];

void* login();
void fetch();
void mutex_init();
void mutex_destroy();

int main(int argc, char const* argv[]) {
	mutex_init();
	srand(time(NULL));

	pthread_t thread[SIZE] = {};
	for (int i = 0; i < SIZE; i++) {
		pthread_create(&thread[i], NULL, login, NULL);
	}
	for (int i = 0; i < SIZE; i++) {
		pthread_join(thread[i], NULL);
	}

	mutex_destroy();

	int slobodno = 0;
	int zauzeto = 0;
	for (int i = 0; i < SIZE; i++) {
		if (mjesto[i] == 0) {
			slobodno++;
		}
		else {
			zauzeto++;
		}
	}

	printf("Broj zauzetih sjedala: %d\n", zauzeto);
	printf("Broj slobodnih sjedala: %d\n", slobodno);

	return 0;
}

void* login() {
	sleep(rand() % 5 + 1);
	fetch();

	int choice = 0;
	while (1) {
		do {
			choice = rand() % SIZE;
		} while (mjesto[choice] != 0);
		pthread_mutex_lock(&mutex[choice]);
		if (mjesto[choice] == 0) {
			if (rand() % 2 == 0)
			{
				sleep(rand() % 2 + 1);
				mjesto[choice] = 1;
				pthread_mutex_unlock(&mutex[choice]);
				break;
			}
		}
		pthread_mutex_unlock(&mutex[choice]);
	}
	return 0;
}

void mutex_init() {
	for (int i = 0; i < SIZE; i++) {
		assert(pthread_mutex_init(&mutex[i], NULL) == 0); //Null-> defaultne atribute za mutex PTHREAD_MUTEX_NORMAL
	}
}

void mutex_destroy() {
	for (int i = 0; i < SIZE; i++) {
		assert(pthread_mutex_destroy(&mutex[i]) == 0);
	}
}

void fetch() {
	sleep(rand() % 3 + 1);
}