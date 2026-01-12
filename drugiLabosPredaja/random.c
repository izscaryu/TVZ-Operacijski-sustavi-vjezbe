#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 100000

char polje[MAX] = {};

int main(int argc, char* args[])
{
	srand(time(NULL));
	for (int i = 0; i < MAX; i++)
	{
		polje[i] = rand() % 2;
		if (polje[i]==0)
		{
			polje[i] = -1;
		}
	}
	for (int i = 0; i < MAX; i++)
	{
		printf("%d\n", polje[i]);
	}
}

