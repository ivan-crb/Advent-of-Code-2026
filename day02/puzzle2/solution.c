#define OK 0
#define MAX_BUFFER 1000

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char waypointOrder[6] = {'o', 'y', 'g', 'b', 'v', 'r'};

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

    int count[6] = {0};
    for (int i = 0; i < programLen; i++) {
        int index = -1;
        for (int j = 0; j < 6 && index < 0; j++) {
            if (program[i] == waypointOrder[j]) index = j;
        }
        count[index]++;
    }

    int distance = 0;
    int currentIndex = 5;
    for (int i = 5; i >= 0; i--) {
        distance += 6 - abs(currentIndex - i);
        distance += (count[i] - 1) * 6;

        currentIndex = i;
    }

    printf("%d\n", distance);

    return OK;
}