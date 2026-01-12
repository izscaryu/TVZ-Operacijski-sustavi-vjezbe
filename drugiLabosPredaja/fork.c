#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Fale argumenti!\n");
        return -1;
    }

    setbuf(stdout, NULL);
    int brojac = atoi(argv[1]);

    for (int i = 0; i < brojac; i++) {
        pid_t pid = fork();

        if (pid == -1) {
            printf("Greška pri stvaranju procesa #%d!\n", i + 1);
            perror("fork");
            break;
        }
        else if (pid == 0) {
            printf("Dijete #%d\n", i + 1);
            exit(0);
        }
        else {
            printf("Roditelj #%d\n", i + 1);
        }
    }

    for (int i = 0; i < brojac; i++) {
        wait(NULL); 
    }

    return 0;
}