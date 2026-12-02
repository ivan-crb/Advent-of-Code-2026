#define OK 0
#define MAX_BUFFER 100
#define MAX 1000
#define MAX_TOP 3

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int long count;
    int index;
} countIndex;

int comparator(const void * elem1, const void * elem2) {
    int long count1 = *((long int*)elem1);
    int long count2 = *((long int*)elem2);

    return count1 - count2;
}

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

    long int count[MAX] = {0};

    char id[MAX_BUFFER];
    int r = fscanf(fd, "%s", id);

    while(r > 0) {
        long int idNum = strtol(id, NULL, 10);
        count[idNum] += 1;

        r = fscanf(fd, "%s", id);
    }

    countIndex nums[MAX];
    for (int i = 0; i < MAX; i++) {
        nums[i].count = count[i];
        nums[i].index = i;
    }

    qsort(nums, MAX, sizeof(countIndex), comparator);

    long int multiplication = 1;
    int multiplicated = 0;
    for (int i = 0; i < MAX && multiplicated < MAX_TOP; i++) {
        if (nums[i].count != 0) {
            multiplication *= nums[i].index;
            multiplicated += 1;
        }
    }

    fprintf(stdout, "%ld\n", multiplication);

    return OK;
}