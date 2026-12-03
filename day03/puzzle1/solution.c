#define OK 0
#define MAX_BUFFER 1000

#include <stdio.h>
#include <string.h>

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

    
    char forest[MAX_BUFFER][MAX_BUFFER];

    int nLines = 0;
    while (fscanf(fd, "%s", forest[nLines]) > 0) {
        nLines++;
    }
    int lineLen = strlen(forest[0]);

    int count = 0;
    for (int i = 0; i < nLines; i++) {
        for (int j = 0; j < lineLen; j++) {
            if (forest[i][j] == '#') {
                for (int offset = 1; offset < nLines - i && offset < lineLen - j; offset++) {
                    if (forest[i+offset][j] == '#' && forest[i][j+offset] == '#' && forest[i+offset][j+offset] == '#') count++;
                }
            }
        }
    }

    printf("%d\n", count);

    return OK;
}