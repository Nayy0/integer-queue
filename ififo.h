#ifndef IFIFO_H
#define IFIFO_H

/**
 * Callback type used by ififo_apply(): a function taking a single int
 * argument and returning nothing.
 */
typedef void (func_t)(int);

/* Integer FIFO queue. */

/**
 * Opaque node of the linked list used internally by the queue.
 * Never manipulated directly by client code.
 */
struct ififo_node_s;

/**
 * Opaque FIFO queue structure.
 * Keeps track of the first and last node of the underlying linked list.
 */
struct ififo_s;

/*
 * Functions returning an int as a status code return 0 on success,
 * and -1 on failure.
 */

/**
 * Allocate and initialize a new, empty queue.
 *
 * @return A pointer to the newly allocated queue, or NULL if the
 *         allocation failed.
 */
extern struct ififo_s *ififo_new();

/**
 * Check whether a queue is empty.
 *
 * @param f Pointer to the queue to test. Must not be NULL.
 * @return A non-zero value if the queue is empty, 0 otherwise.
 */
extern int ififo_is_empty(struct ififo_s *f);

/**
 * Add an integer value at the back of the queue.
 *
 * @param f   Pointer to the queue. Must not be NULL.
 * @param val Integer value to enqueue.
 * @return 0 on success, -1 on failure (e.g. allocation failure).
 */
extern int ififo_enqueue(struct ififo_s *f, int val);

/**
 * Remove the element at the front of the queue.
 *
 * @param f   Pointer to the queue. Must not be NULL.
 * @param res If not NULL, the value of the removed element is stored
 *            at this address. Ignored if the queue is empty.
 * @return 0 on success (including when the queue was already empty),
 *         -1 on failure.
 */
extern int ififo_dequeue(struct ififo_s *f, int *res);

/**
 * Get the value of the element at the front of the queue, without
 * removing it or otherwise modifying the queue.
 *
 * @param f Pointer to the queue. Must not be NULL.
 * @return The value stored at the front of the queue, or 0 if the
 *         queue is empty.
 */
extern int ififo_head(const struct ififo_s *f);

/**
 * Apply a function to the value of every node in the queue, in order,
 * from the first to the last element. The queue itself is not
 * modified.
 *
 * @param f  Pointer to the queue. Must not be NULL.
 * @param fn Function to apply to each stored value. Must not be NULL.
 * @return 0 on success, -1 on failure.
 */
extern int ififo_apply(struct ififo_s *f, func_t *fn);

/**
 * Free all memory associated with a queue, including every remaining
 * node. The pointer f must not be used afterwards.
 *
 * @param f Pointer to the queue to free. Must not be NULL.
 * @return 0 on success, -1 on failure.
 */
extern int ififo_del(struct ififo_s *f);

#endif