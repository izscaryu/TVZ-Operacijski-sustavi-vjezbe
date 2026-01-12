#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <assert.h>
#include <string.h>

void* tin();
void* davor();
void* ivica();
void* ivan();
void* kuharica();

typedef enum {
	cokolada, cevapi, janjetina, strukle, grah, keksi, kelj, jabuka, size
} Jelo;

typedef struct {
	int brojPojedenih;
	int brojOdbijenih;
	int brojPraznih;
} pojeoStatus;

void programiranje(char* ime);
void spavanje(char* ime);
void tinAutoServis();
void aktivnost();
int pojeo(char* ime);
void printStatus(char* ime, pojeoStatus status);

pthread_mutex_t mutex; //zastita stola
pthread_mutex_t printMutex; //ispisa
pthread_cond_t cond_prazan_stol; //uvjetna 
int brojJela;
Jelo stol = -1;

int main(int argc, char* argv[]) {
	assert(pthread_mutex_init(&mutex, NULL) == 0);
	assert(pthread_mutex_init(&printMutex, NULL) == 0);
	assert(pthread_cond_init(&cond_prazan_stol, NULL) == 0);

	if (argc < 2) {
		printf("Missing arguments\n");
		return 1;
	}

	brojJela = atoi(argv[1]);

	srand(time(NULL));
	pthread_t thread[5];

	pthread_create(&thread[0], NULL, tin, NULL);
	pthread_create(&thread[1], NULL, davor, NULL);
	pthread_create(&thread[2], NULL, ivica, NULL);
	pthread_create(&thread[3], NULL, ivan, NULL);
	pthread_create(&thread[4], NULL, kuharica, NULL);

	pthread_join(thread[0], NULL);
	pthread_join(thread[1], NULL);
	pthread_join(thread[2], NULL);
	pthread_join(thread[3], NULL);
	pthread_join(thread[4], NULL);

	assert(pthread_mutex_destroy(&mutex) == 0); //assert --> ako true nastavi samo dalje 
	assert(pthread_mutex_destroy(&printMutex) == 0);
	assert(pthread_cond_destroy(&cond_prazan_stol) == 0);

	return 0;
}

void* tin() {
	char* ime = "Tin";
	pojeoStatus status = {};
	while (brojJela > 0 || stol != -1) {
		spavanje(ime);
		programiranje(ime);
		int res = pojeo(ime);
		if (res == 1) status.brojPojedenih++;
		else if (res == 0) status.brojOdbijenih++;
		else status.brojPraznih++;
		tinAutoServis();
	}
	printStatus(ime, status);
	return 0;
}

void* davor() {
	char* ime = "Davor";
	pojeoStatus status = {};
	while (brojJela > 0 || stol != -1) {
		spavanje(ime);
		programiranje(ime);
		int res = pojeo(ime);
		if (res == 1) status.brojPojedenih++;
		else if (res == 0) status.brojOdbijenih++;
		else status.brojPraznih++;
		aktivnost();
	}
	printStatus(ime, status);
	return 0;
}

void* ivica() {
	char* ime = "Ivica";
	pojeoStatus status = {};
	while (brojJela > 0 || stol != -1) {
		spavanje(ime);
		aktivnost();
		int res = pojeo(ime);
		if (res == 1) status.brojPojedenih++;
		else if (res == 0) status.brojOdbijenih++;
		else status.brojPraznih++;
		programiranje(ime);
	}
	printStatus(ime, status);
	return 0;
}

void* ivan() {
	char* ime = "Ivan";
	pojeoStatus status = {};
	while (brojJela > 0 || stol != -1) {
		spavanje(ime);
		aktivnost();
		int res = pojeo(ime);
		if (res == 1) status.brojPojedenih++;
		else if (res == 0) status.brojOdbijenih++;
		else status.brojPraznih++;
		programiranje(ime);
	}
	printStatus(ime, status);
	return 0;
}

void* kuharica() {
	while (brojJela > 0) {
		printf("Kuharica kuha -> Preostalo: %d\n", brojJela);
		sleep(rand() % 2 + 1);

		pthread_mutex_lock(&mutex);

		/* kritični odsječak*/

		while (stol != -1 && brojJela > 0) {
			printf("Kuharica ceka da se stol isprazni\n");
			pthread_cond_wait(&cond_prazan_stol, &mutex);
		}

		if (brojJela > 0) {
			stol = rand() % size;
			brojJela--;
			printf("Kuharica je stavila jelo #%d na stol. Preostalo: %d\n", stol, brojJela);
		}

		pthread_mutex_unlock(&mutex);

		printf("Kuharica odmara\n");
		sleep(rand() % 2 + 1);
	}
	pthread_cond_broadcast(&cond_prazan_stol);
	return 0;
}

void programiranje(char* ime) {
	printf("%s sada programira\n", ime);
	int num = rand() % 10 + 1;
	long long res = 1;
	for (int i = 1; i <= num; i++) {
		res *= i;
	}
}

void spavanje(char* ime) {
	printf("%s sada spava\n", ime);
	sleep(rand() % 6 + 5);
}

void tinAutoServis() {
	int sansa = rand() % 100;
	if (sansa < 25) {
		sleep(4);
	}
	else if (sansa < 45) {
		sleep(2);
	}
	else {
		aktivnost();
	}
}

void aktivnost() {
	sleep(rand() % 3 + 2);
}

int pojeo(char* ime) {
	printf("%s sada ide jesti\n", ime);
	pthread_mutex_lock(&mutex);
	int retValue;

	if (!strcmp(ime, "Tin")) {
		if (stol != cevapi && stol != janjetina && stol != -1) {
			retValue = 1; stol = -1;
		}
		else if (stol == -1) {
			retValue = -1;
		}
		else {
			retValue = 0;
		}
	}
	else if (!strcmp(ime, "Davor")) {
		if (stol != cokolada && stol != keksi && stol != -1) {
			retValue = 1; stol = -1;
		}
		else if (stol == -1) {
			retValue = -1;
		}
		else {
			retValue = 0;
		}
	}
	else if (!strcmp(ime, "Ivica")) {
		if (stol != kelj && stol != grah && stol != -1) {
			retValue = 1; stol = -1; //pojeo
		}
		else if (stol == -1) { //prazan stol
			retValue = -1;
		}
		else { //odbio
			retValue = 0;
		}
	}
	else if (!strcmp(ime, "Ivan")) {
		if (stol != strukle && stol != -1) {
			retValue = 1; stol = -1;
		}
		else if (stol == -1) {
			retValue = -1;
		}
		else {
			retValue = 0;
		}
	}

	if (stol == -1 && retValue == 1) {
		pthread_cond_broadcast(&cond_prazan_stol);
	}

	pthread_mutex_unlock(&mutex);

	if (retValue == 1) printf("%s je POJEO jelo.\n", ime);
	else if (retValue == 0) printf("%s je ODBIO jelo.\n", ime);
	else printf("%s je nasao PRAZAN stol.\n", ime);

	return retValue;
}

void printStatus(char* ime, pojeoStatus status) {
	pthread_mutex_lock(&printMutex);
	printf("Pojedeno: %d puta\n", status.brojPojedenih);
	printf("Odbijeno: %d puta\n", status.brojOdbijenih);
	printf("Prazan stol: %d puta\n\n", status.brojPraznih);
	pthread_mutex_unlock(&printMutex);
}