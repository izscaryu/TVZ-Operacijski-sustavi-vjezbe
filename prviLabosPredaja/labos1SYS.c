#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        write(1, "Fale argumenti\n", 15);
        write(1, "Upotreba: ./copysys izvorna odredisna [velicina_buffera]\n", 57);
        return -1;
    }

    int zastavicaCitanje = O_RDONLY;
    int in = open(argv[1], zastavicaCitanje);
    if (in < 0) {
        write(1, "Greska pri otvaranju izvorne datoteke\n", 39);
        return -1;
    }

    int zastavicaPisanje = O_WRONLY | O_TRUNC | O_CREAT; // brise ak postoji
    int dozvole = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;

    int out = open(argv[2], zastavicaPisanje, dozvole);
    if (out < 0) {
        write(1, "Greska pri otvaranju odredisne datoteke\n", 40);
        close(in);
        return -1;
    }
    int buffer_size = 1; //defaultni
    if (argc > 3) {
        buffer_size = atoi(argv[3]); //kod terminala bitno!!
        if (buffer_size <= 0) {
            write(1, "Neispravna velicina buffera\n", 28);
            close(in);
            close(out);
            return -1;
        }
    }

    char* buffer = malloc(buffer_size);
    if (!buffer) {
        write(1, "Greska pri alokaciji memorije\n", 31); 
        close(in);
        close(out);
        return -1;
    }

    while (1) {
        int numRead = read(in, buffer, buffer_size);
        if (numRead <= 0) {
            break;
        }
        if (write(out, buffer, numRead) != numRead) {
            write(1, "Greska pri pisanju u datoteku\n", 31);
            break;
        }
    }
    free(buffer);
    close(in);
    close(out);
    return 0;
}