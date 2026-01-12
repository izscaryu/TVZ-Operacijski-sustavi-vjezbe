#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Fale ti argumenti\n");
        printf("Usage: %s src dest [buffer_size]\n", argv[0]);
        return -1;
    }

    FILE* in = fopen(argv[1], "rb");
    if (!in) {
        printf("Greska pri otvaranju izvorne datoteke\n");
        return -1;
    }

    FILE* out = fopen(argv[2], "wb");
    if (!out) {
        printf("Greska pri otvaranju odredisne datoteke\n");
        fclose(in);
        return -1;
    }

    int buffer_size = 1;
    if (argc > 3) {
        buffer_size = atoi(argv[3]);
        if (buffer_size <= 0) {
            printf("Buffer ne smije biti taj broj!!\n");
            fclose(in);
            fclose(out);
            return -1;
        }
    }

    char* buffer = malloc(buffer_size);
    if (!buffer) {
        printf("Memorijska alokacija nije dobra!!\n");
        fclose(in);
        fclose(out);
        return -1;
    }

    while (1) {
        int numRead = fread(buffer, 1, buffer_size, in);
        if (numRead <= 0) {
            break;
        }
        if (fwrite(buffer, 1, numRead, out) != numRead) {
            printf("Nismo uspjeli pistati u output file\n");
            break;
        }
    }
    free(buffer);
    fclose(in);
    fclose(out);
    return 0;
}