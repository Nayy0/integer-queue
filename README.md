# Integer Queue (FIFO)

## Project

This project is an implementation of an integer queue in C, following the
FIFO principle (*first in, first out*): the first values pushed into the
queue are the first ones to come out.

The queue is implemented as a singly linked list of nodes, each node
holding one integer value. The queue structure itself keeps a reference to
both the first and the last node of the list, so that new values can be
added at the back of the queue without having to walk through the whole
list each time.

```c
struct ififo_node_s {
    int value;                  /* value stored in the node */
    struct ififo_node_s *next;  /* next node, NULL if this is the last one */
};

struct ififo_s {
    struct ififo_node_s *first; /* front of the queue */
    struct ififo_node_s *last;  /* back of the queue */
};
```

## Features

The public API is defined in `ififo.h` and implemented in `ififo.c`:

- **`ififo_new`** — allocates and initializes a new, empty queue. Returns a
  pointer to the queue, or `NULL` if the allocation failed.
- **`ififo_is_empty`** — checks whether a queue is empty.
- **`ififo_enqueue`** — adds a new integer value at the back of the queue.
- **`ififo_dequeue`** — removes the element at the front of the queue,
  optionally storing its value at a given address.
- **`ififo_head`** — returns the value at the front of the queue, without
  removing it or modifying the queue.
- **`ififo_apply`** — applies a given function to the value of every node
  in the queue, in order, from the first to the last element.
- **`ififo_del`** — frees all memory associated with a queue, including
  every remaining node.

## Build and test

```sh
make        # builds the project
make test   # builds test_ififo, runs it, and compares its output to sortie.txt
```

Memory management can be checked with `valgrind`:

```sh
valgrind --leak-check=full ./test_ififo
```

## Context

This project was completed as part of a lab assignment (TP) in the
computer science curriculum at Université de Lille. The queue module
implemented here is reused in a later assignment (TP 9) of the same
course.