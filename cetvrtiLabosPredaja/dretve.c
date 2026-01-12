#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h> 

int zbroj = 0;

void* childZbroj(void* arg);

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("Missing arguments\n");
		return -1;
	}

	int procCount = atoi(argv[1]);
	if (procCount<=0)
	{
		printf("Broj mora biti pozitivan!");
		return -1;
	}

	pthread_t* thread = calloc(procCount, sizeof(*thread));
	if (!thread)
	{
		perror("Alokacija nije uspjela!");
		return -1;
	}

	void* status;
	for (int i = 0; i < procCount; i++) {
		pthread_create(&thread[i], NULL, childZbroj, NULL);
	}
	for (int i = 0; i < procCount; i++) { //oslobada resurse dretve
		pthread_join(thread[i], &status); //adresa povratne vrijednosti
	}

	printf("Zbroj: %d\n", zbroj);

	free(thread);
	return 0;
}

void* childZbroj(void* arg) {
	zbroj++;
	return NULL;
}
