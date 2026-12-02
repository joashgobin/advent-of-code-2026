/*

   --- Part Two ---
   That worked perfectly! The Elves quickly locate all the contraptions, apparatuses, and gizmos they need.

   While they're loaded onto the train, you go to help the Elves looking for the remaining three types of things they need: thingamabobs, thingamajigs, and screws. One of the Elves vaguely recalls her grandfather complaining about how he had to walk all the way across the shed every time he needed a thingamajig, thingamabob, or a screw, since there were always so few containers of each.

   This time, you'll need to identify the three least common IDs in the list. In the example list above, the three least common IDs are 45, 78, and 55; these multiply together to produce 193050.

   Analyze your list of IDs again. What do you get if you multiply together the three IDs which appear least often?

*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int test(const char *filename){
  FILE *fpr = fopen(filename, "r");
  if (fpr == NULL) {
    return -1;
  }

  int line_count = 0;
  int id;
  // get file line count
  while (fscanf(fpr, "%d",&id) != EOF) {
      line_count+=1;
  }
  printf("line count: %d\n",line_count);

  int *arr = malloc(sizeof(int)*line_count*2);
  fpr = fopen(filename, "r");
  int lineNumber = 0;
  while (fscanf(fpr, "%d", &id) != EOF) {
      arr[lineNumber*2] = id;
      arr[lineNumber*2+1] = 0;
      lineNumber++;
  }

  fclose(fpr);

  int first_idx=0,second_idx=0,third_idx=0;
  int highest_count = 0;
  // for every number being counted
  for (int i=0;i<line_count;i++){

      // for every number being compared to the number being counted
      for (int j=0;j<line_count;j++){
          // if number being compared matches the number being counted
          if (arr[j*2]==arr[i*2]){
              // increment tally for number being counted
              arr[j*2+1]++;
              // stop count tallying for recurrent instances of the same number
              break;
          }

          if (arr[i*2+1]<highest_count){
              highest_count = arr[i*2+1];
              first_idx=i*2;
              second_idx=i*2;
              third_idx=i*2;
          }
      }
  }

  // printf("smallest count: %d, value: %d\n",arr[first_idx+1],arr[first_idx]);

  for (int i=0;i<line_count;i++){
      printf("value: %d, count: %d\n", arr[i*2],arr[i*2+1]);
      if (arr[i*2+1]>0){
          // only display if count exceeds zero
          // printf("value: %d, count: %d\n", arr[i*2],arr[i*2+1]);

          if (arr[i*2+1]<arr[first_idx+1]){
              third_idx = second_idx;
              second_idx = first_idx;
              first_idx = i*2;
          }else if (arr[i*2+1]<arr[second_idx+1]) {
              third_idx = second_idx;
              second_idx = i*2;
          }else if (arr[i*2+1]<arr[third_idx+1]){
              third_idx = i*2;
          }
      }
  }

  printf("first highest: %d\n",arr[first_idx]);
  printf("second highest: %d\n",arr[second_idx]);
  printf("third highest: %d\n",arr[third_idx]);
  printf("product: %d\n",arr[first_idx]*arr[second_idx]*arr[third_idx]);

  free(arr);
  return 0;
}

int main(void) {
    test("input.txt");
    test("sample.txt");
    return 0;
}
