#include <stdio.h>
#include <stdlib.h>

#define ERROR -1
#define SUCCESS 0

typedef struct Rope {
  struct Rope *left, *right, *parent; // pointers to neighboor nodes

  int left_length;  // length in characters of the string the the left side of
                    // root
  int total_length; // length in characters of the string in both sides of root
  char *str;        // string stored in leaf node
} Rope;

Rope *allocateRope(char *str);
void printString(Rope *rope);

int main() {
  int size = 5;

  char buffer[size];
  char *s1, *s2 = buffer;

  s1 = "aaaaa";
  s2 = "bbbbb";

  printf("String: %s", s1);
  /*
  Rope *head = allocateRope(NULL);
  head->left = allocateRope(s1);
  head->right = allocateRope(s2);
  head->left_length = 5;
  head->total_length = 10;

  printString(head);
  */
  return 0;
}

Rope *allocateRope(char *str) {
  Rope *new_rope = (Rope *)malloc(sizeof(Rope));

  if (!new_rope) {
    printf("ERROR! Rope not allocated");
    return NULL;
  }

  new_rope->left = new_rope->right = new_rope->parent = NULL;
  new_rope->left_length = new_rope->total_length = 0;
  new_rope->str = str;

  return new_rope;
}

/*
void insertString(Rope **pStart, char *str, int index) {
  Rope pLocal = *pStart;
  Rope *new_rope = allocateRope(str);

  // Get to leaf node



  if(!new_rope || !pStart || !(*pStart))
    return;

  // Setting lower and upper bounds for the index insertion
  if(index > pLocal->weight)
    index = pLocal->weight;
  else if(index < 0)
    index = 0;

  while(true) {
    if(pLocal->weight > index)
      pLocal = pLocal->
  }
}
*/

Rope *concatenateRopes(Rope *left_rope, Rope *right_rope) {

  // Its missing the case: if you want to concatenate a leftRope with Null, it
  // should still create a new parent, which should have its weight recalculated
  // (same thing with rightSide but the weight will be 0. It should always add a
  // new parent instead of just returning the same tree)
  if (!left_rope)
    return right_rope;
  if (!right_rope)
    return left_rope;

  Rope *new_rope = allocateRope(NULL);
  if (!new_rope)
    return NULL;

  new_rope->left = left_rope;
  new_rope->right = right_rope;
  left_rope->parent = right_rope->parent = new_rope;

  new_rope->total_length = left_rope->total_length + right_rope->total_length;

  return new_rope;
}

void printString(Rope *rope) {
  if (!rope)
    return;

  printString(rope->left);
  if (rope->str)
    printf("%s", rope->str);
  printString(rope->right);
}
