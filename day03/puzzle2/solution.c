#define OK 0
#define MAX_BUFFER 1000
#define MAX_LEN 100000

#include <stdio.h>
#include <string.h>

typedef struct {
    int point1_x, point1_y, point2_x, point2_y, point3_x, point3_y, point4_x, point4_y;
} square;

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

    square squares[MAX_LEN];
    int nSquares = 0;

    for (int i = 0; i < nLines; i++) {
        for (int j = 0; j < lineLen; j++) {
            if (forest[i][j] == '#') {
                for (int offset = 1; offset < nLines && offset < lineLen ; offset++) {
                    for (int x = 0; x <= offset; x++) {
                        int y = offset - x;
                        if (x < lineLen && y < nLines && forest[i+y][j+x] == '#' && forest[i+x][j-y] == '#' && forest[i+x+y][j+x-y] == '#') {
                            int squareExists = 0;
                            for (int k = 0; k < nSquares && !squareExists; k++) {
                                int point1Exists = 0;
                                int point2Exists = 0;
                                int point3Exists = 0;
                                int point4Exists = 0;
                                if (squares[k].point1_x == j && squares[k].point1_y == i || 
                                    squares[k].point1_x == j+x && squares[k].point1_y == i+y || 
                                    squares[k].point1_x == j-y && squares[k].point1_y == i+x || 
                                    squares[k].point1_x == j+x-y && squares[k].point1_y == i+x+y
                                ) point1Exists = 1;
                                if (squares[k].point2_x == j && squares[k].point2_y == i || 
                                    squares[k].point2_x == j+x && squares[k].point2_y == i+y || 
                                    squares[k].point2_x == j-y && squares[k].point2_y == i+x || 
                                    squares[k].point2_x == j+x-y && squares[k].point2_y == i+x+y
                                ) point2Exists = 1;
                                if (squares[k].point3_x == j && squares[k].point3_y == i || 
                                    squares[k].point3_x == j+x && squares[k].point3_y == i+y || 
                                    squares[k].point3_x == j-y && squares[k].point3_y == i+x || 
                                    squares[k].point3_x == j+x-y && squares[k].point3_y == i+x+y
                                ) point3Exists = 1;
                                if (squares[k].point3_x == j && squares[k].point4_y == i || 
                                    squares[k].point3_x == j+x && squares[k].point4_y == i+y || 
                                    squares[k].point3_x == j-y && squares[k].point4_y == i+x || 
                                    squares[k].point3_x == j+x-y && squares[k].point4_y == i+x+y
                                ) point4Exists = 1;

                                if (point1Exists && point2Exists && point3Exists && point4Exists) squareExists = 1;
                            }

                            if (!squareExists) {
                                squares[nSquares].point1_x = j;
                                squares[nSquares].point1_y = i;
                                squares[nSquares].point2_x = j+x;
                                squares[nSquares].point2_y = i+y;
                                squares[nSquares].point3_x = j-y;
                                squares[nSquares].point3_y = i+x;
                                squares[nSquares].point4_x = j+x-y;
                                squares[nSquares].point4_y = i+x+y;
                                nSquares++;
                            }
                        }
                    }
                    
                }
            }
        }
    }

    printf("%d\n", nSquares);

    return OK;
}