/*

   --- Day 1: Dusty Shed ---
   "So, you know how we've been having such bad weather?" The Elf's hat is
   almost blown off her head as she leads you further into the outskirts of the
   North Pole complex. "The planes haven't been able to fly for a while, which
   means we're getting quite low on supplies. If we don't get new parts soon, we
   won't have time to make all the presents for Christmas!"

   She leads you around a corner and toward a building you've never been inside.
   "Of course, we haven't always used planes." You almost trip over a long piece
   of metal as she slowly pushes open a rusty door on the side of the building.
   It takes your vision a few moments to adjust to the darkness; at first, all
   you can make out is dust and cobwebs.

   "That brings us to our backup plan." You finally manage to resolve the large
   machine in the middle of the room: it's a giant Christmas train! Elves are
   hurriedly cleaning, organizing, loading, and otherwise preparing the train
   for immediate departure.

   The Elf carefully leads you through the chaos. "There's an old rail network
   that reaches enough of the important facilities near here to get us what we
   need, if you're quick." Clearly, the Elves have already decided that you will
   be going on this mission.

   To save Christmas, the Elves need you to return with the supplies they need
   by December 12th.

   Collect stars by solving puzzles. Two puzzles will be made available on each
   day; the second puzzle is unlocked when you complete the first. Each puzzle
   grants one star. Good luck!

   There are only six more types of things that the Elves need to find and load
   on the train before it can depart. All of the crates, tanks, boxes, and bins
   are labeled with the ID number of the type of thing they contain; the Elves
   have even found a list of each container's ID number (your puzzle input) for
   you to reference.

   Unfortunately, although there was clearly a careful inventory management
   system at work here once, those records seem to have been lost, and so nobody
   remembers what each ID actually means.

   You approach a group of Elves searching for the contraptions, gizmos, and
   apparatuses. They have had no luck searching through the hundreds of crates,
   but one of the Elves seems to recall that they used to have a lot of
   apparatuses and gizmos and contraptions.

   Maybe there's a faster way to find what they're looking for: identify the
   three most common IDs in the list. For example:

   57
   57
   55
   57
   76
   78
   57
   45
   43
   78
   43
   76
   43
   78
   57
   45
   57
   76
   43
   43
   76
   In this list, the three most common IDs are 76, 57, and 43. Surely, these are
   the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs
   together gives 186276.)

   Analyze your list of IDs. What do you get if you multiply together the three
   IDs which appear most often?

*/

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int test(const char *filename) {
  FILE *fpr = fopen(filename, "r");
  if (fpr == NULL) {
    return -1;
  }

  int line_count = 0;
  int id;
  // get file line count
  while (fscanf(fpr, "%d", &id) != EOF) {
    line_count += 1;
  }
  printf("line count: %d\n", line_count);

  int *arr = malloc(sizeof(int) * line_count * 2);
  fpr = fopen(filename, "r");
  int lineNumber = 0;
  while (fscanf(fpr, "%d", &id) != EOF) {
    arr[lineNumber * 2] = id;
    arr[lineNumber * 2 + 1] = 0;
    lineNumber++;
  }

  fclose(fpr);

  int first_idx = 0, second_idx = 0, third_idx = 0;
  int smallest_count = INT_MAX;
  // for every number being counted
  for (int i = 0; i < line_count; i++) {

    // for every number being compared to the number being counted
    for (int j = 0; j < line_count; j++) {
      // if number being compared matches the number being counted
      if (arr[j * 2] == arr[i * 2]) {
        // increment tally for number being counted
        arr[j * 2 + 1]++;
        // stop count tallying for recurrent instances of the same number
        break;
      }

      if (arr[i * 2 + 1] < smallest_count) {
        smallest_count = arr[i * 2 + 1];
        first_idx = i * 2;
        second_idx = i * 2;
        third_idx = i * 2;
      }
    }
  }

  printf("smallest count: %d, value: %d\n", arr[first_idx + 1], arr[first_idx]);

  for (int i = 0; i < line_count; i++) {
    if (arr[i * 2 + 1] > 0) {
      // only display if count exceeds zero
      printf("value: %d, count: %d\n", arr[i * 2], arr[i * 2 + 1]);

      if (arr[i * 2 + 1] > arr[first_idx + 1]) {
        third_idx = second_idx;
        second_idx = first_idx;
        first_idx = i * 2;
      } else if (arr[i * 2 + 1] > arr[second_idx + 1]) {
        third_idx = second_idx;
        second_idx = i * 2;
      } else if (arr[i * 2 + 1] > arr[third_idx + 1]) {
        third_idx = i * 2;
      }
    }
  }

  printf("first highest: %d\n", arr[first_idx]);
  printf("second highest: %d\n", arr[second_idx]);
  printf("third highest: %d\n", arr[third_idx]);
  printf("product: %d\n", arr[first_idx] * arr[second_idx] * arr[third_idx]);

  free(arr);
  return 0;
}

int main(void) {
  test("input.txt");
  test("sample.txt");
  return 0;
}
