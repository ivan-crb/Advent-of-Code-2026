#define OK 0
#define MAX_BUFFER 1000

#include <stdio.h>
#include <string.h>

char waypointOrder[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

int main(int argc, char **argv) {

    if (argc < 2) {
        fprintf(stderr, "Error: No input file provided\n");
        return OK;
    }

    FILE *fd = fopen(argv[1], "r");

    if (fd == NULL) {
        fprintf(stderr, "Error: Couldn't open input file\n");
        return OK;
    }

    
    char program[MAX_BUFFER];
    fscanf(fd, "%s", program);

    int programLen = strlen(program);
    int distance = 0;
    int currentIndex = 0;
    for (int i = 0; i < programLen; i++) {
        do {
            currentIndex = (currentIndex+1) % 6;
            distance++;
        }
        while (waypointOrder[currentIndex] != program[i]);
    }

    printf("%d\n", distance);

    return OK;
}