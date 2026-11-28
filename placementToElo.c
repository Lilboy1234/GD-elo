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

// easiest level = 1 elo
// hardest level = c elo

int main(int argc, char *argv[]) {
  if (argc == 1) {
    printf("no level given by user");
    return 1;
  }
  
  int placements[10] = {0};

  // levels list from levels.h
  for (int i = 0; i < level_count; i++) {
    for (int j = 1; j < argc; j++) {
      if (strcmp(argv[j],levels[i]) == 0) {
        placements[j-1] = i+1;
      }
    }
  }
  
  int total = 0;

  for (int i = 0; i < argc-1; i++) {
    if (placements[i] == 0) {
        printf("invalid input: %s\n", argv[i+1]);
        return 1;
    }
    total += round(((c-1)*(1-pow((double)(placements[i]-1)/(c-1),p)))+1);
  }

  // the formula right here
  // int answer = round(((c-1)*(1-pow((double)(ui-1)/(c-1),p)))+1);

  // print out elo with %d corresponding to answer
  printf("elo: %d\n",total);

  // exit program with 0 to show successful program 
  return 0;
}
