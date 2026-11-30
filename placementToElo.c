#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "levels.h" // ai made a script that makes a level list

// an elo system for aredl levels
//
// just add the sum for every elo of every extreme a player beats then you get a players elo
//
// might do something for non-extreme levels one day (aka never)

const int c = level_count; // count of how many levels on aredl from levels.h
const float p = 0.2; // power used in formula 0.2 means Bloodbath is 195 (194.74775901) and Tidal Wave is 1105 (1104.82571698)

int* sort(int placements[], int size) {
    int* sorted = malloc(size * sizeof(int));
    if (sorted == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        sorted[i] = placements[i];
    }

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (sorted[j] > sorted[j + 1]) {
                int temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    return sorted;
}

// easiest level = 1 elo
// hardest level = c elo

int main(int argc, char *argv[]) {
  if (argc == 1) {
    printf("no level given by user");
    return 1;
  }else if (argc-1 > 10) {
    printf("only put top ten hardest levels you've beaten");
    return 1;
  }
  
  int placements[10] = {0};

  for (int i = 0; i < level_count; i++) {
    for (int j = 1; j < argc; j++) {
      if (strcmp(argv[j],levels[i]) == 0) {
        placements[j-1] = i+1;
      }
    }
  }
  
  int total = 0;
  int scores[10];
  int* sorted = sort(placements,argc-1); 
  for (int i = 0; i < argc-1; i++) {
    if (placements[i] == 0) {
        printf("invalid input: %s\n", argv[i+1]);
        return 1;
    }
    // hardest level : 100% of elo
    // 2nd hardest : 91%
    // 3rd hardest : 82%
    // ....
    int answer = round(((c-1)*(1-pow((double)(sorted[i]-1)/(c-1),p)))+1) * (1-(i*0.09));
    total += answer;
    scores[i] = answer;
  }
  
  for (int i = 0; i < argc-1; i++) {
    printf("%s : %d\n", levels[sorted[i]-1],scores[i]);
  }

  printf("elo: %d\n",total);
  free(sorted);
  // exit program with 0 to show successful program 
  return 0;
}
