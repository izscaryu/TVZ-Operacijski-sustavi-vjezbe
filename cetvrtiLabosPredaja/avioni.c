#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX 100

int mjesto[MAX] = {0};

void* prijava(void* arg);
void fetch();

int main(int argc, char const* argv[]) {
	srand(time(NULL));

	pthread_t thread[MAX] = {};

	for (int i = 0; i < MAX; i++) {
		pthread_create(&thread[i], NULL, prijava, NULL);
	}
	for (int i = 0; i < MAX; i++) {
		pthread_join(thread[i], NULL);
	}

	int slobodno = 0;
	int zauzeto = 0;
	for (int i = 0; i < MAX; i++) {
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

void* prijava(void* arg) {

	if (rand() % 2 != 0) {
		sleep(1);
	}

	sleep(rand() % 5 + 1); //prijava 1-5s
	fetch();

	int choice = 0;
	while (1) {
		choice = rand() % MAX;
		if (mjesto[choice] == 0) {
			if (rand() % 2 != 0)
			{
				sleep(rand() % 2 + 1);//onaj api poziv
				mjesto[choice] = 1;
				break;
			}
		}
	}

	return 0;
}

void fetch() {
	sleep(rand() % 3 + 1);
}
