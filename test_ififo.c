#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "ififo.h"

void print_int(int i){
  printf("%d<--", i);
}

int main(){
  struct ififo_s *fifo;
  int i, status;

  fifo = ififo_new();
  if (!fifo){
    perror("Creation file");
    return -1;
  }
  
  status = ififo_enqueue(fifo, 12);   /* → 12 → */
  if (status){
    perror("enqueue");
    return -1;
  }
  status = ififo_enqueue(fifo, 13);   /* → 13 → 12 → */
  if (status){
    perror("enqueue");
    return -1;
  }

  status = ififo_enqueue(fifo, 14);   /* → 14 → 13 → 12 → */
  if (status){
    perror("enqueue");
    return -1;
  }
  ififo_apply(fifo, print_int);
  putchar('\n');
  
  status = ififo_dequeue(fifo, &i);   /* 12 & → 14 → 13 → */
  if (status){
    perror("dequeue");
    return -1;
  }

  printf("%d \n", i);
  ififo_apply(fifo, print_int);
  putchar('\n');

  status = ififo_dequeue(fifo, NULL);   /* 13 & → 14 → */
  if (status){
    perror("dequeue");
    return -1;
  }

  printf("%d \n", i);
  ififo_apply(fifo, print_int);
  putchar('\n');

  status = ififo_dequeue(fifo, &i);   /* 14 & → → */
  if (status){
    perror("dequeue");
    return -1;
  }

  printf("%d \n", i);
  ififo_apply(fifo, print_int);
  putchar('\n');

  status = ififo_del(fifo);
  if (status){
    perror("del");
    return -1;
  }
  return 0;
}
