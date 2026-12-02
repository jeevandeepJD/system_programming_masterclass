/*
 * Drill 2. Time box: 35 minutes. Do this before the Day 7 mock.
 *
 * Bounded buffer: one mutex, two condition variables.
 *
 * bb_init     empty buffer of cap ints, return 0 or -1 if allocation fails
 * bb_put      block while full, then append v
 * bb_get      block while empty, then remove and return the oldest value
 * bb_destroy  free everything
 *
 * A waiter rechecks its condition in a while loop, not an if.
 *
 *   gcc -Wall -Wextra -g -pthread -o 02-bounded-buffer 02-bounded-buffer.c && ./02-bounded-buffer
 * Races (slow, a minute or two):
 *   valgrind --tool=helgrind ./02-bounded-buffer
 */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
	int *buf;
	int cap;
	int head;
	int count;
	pthread_mutex_t lock;
	pthread_cond_t not_full;
	pthread_cond_t not_empty;
} bb_t;

int bb_init(bb_t *b, int cap)
{
	(void)b;
	(void)cap;
	return -1;
}

void bb_put(bb_t *b, int v)
{
	(void)b;
	(void)v;
}

int bb_get(bb_t *b)
{
	(void)b;
	return 0;
}

void bb_destroy(bb_t *b)
{
	(void)b;
}

#define PRODUCERS 4
#define CONSUMERS 4
#define PER_PRODUCER 20000

static bb_t g_bb;
static long long g_sum[CONSUMERS];
static int g_failures;

static void *producer(void *arg)
{
	(void)arg;
	for (int i = 1; i <= PER_PRODUCER; i++)
		bb_put(&g_bb, i);
	return NULL;
}

static void *consumer(void *arg)
{
	long long *sum = arg;
	int n = PRODUCERS * PER_PRODUCER / CONSUMERS;

	for (int i = 0; i < n; i++)
		*sum += bb_get(&g_bb);
	return NULL;
}

static void expect(const char *what, long long got, long long want)
{
	if (got != want) {
		fprintf(stderr, "FAIL %s: got %lld, want %lld\n", what, got, want);
		g_failures++;
	}
}

int main(void)
{
	pthread_t p[PRODUCERS], c[CONSUMERS];
	long long total = 0;

	alarm(10);
	if (bb_init(&g_bb, 8) != 0) {
		fprintf(stderr, "FAIL bb_init\n");
		return 1;
	}

	bb_put(&g_bb, 1);
	bb_put(&g_bb, 2);
	bb_put(&g_bb, 3);
	expect("fifo first", bb_get(&g_bb), 1);
	bb_put(&g_bb, 4);
	expect("fifo second", bb_get(&g_bb), 2);
	expect("fifo third", bb_get(&g_bb), 3);
	expect("fifo fourth", bb_get(&g_bb), 4);

	for (int i = 0; i < 8; i++)
		bb_put(&g_bb, 100 + i);
	for (int i = 0; i < 8; i++)
		expect("wrap", bb_get(&g_bb), 100 + i);

	for (int i = 0; i < CONSUMERS; i++)
		pthread_create(&c[i], NULL, consumer, &g_sum[i]);
	for (int i = 0; i < PRODUCERS; i++)
		pthread_create(&p[i], NULL, producer, NULL);
	for (int i = 0; i < PRODUCERS; i++)
		pthread_join(p[i], NULL);
	for (int i = 0; i < CONSUMERS; i++) {
		pthread_join(c[i], NULL);
		total += g_sum[i];
	}
	expect("threaded sum", total,
	       (long long)PRODUCERS * PER_PRODUCER * (PER_PRODUCER + 1) / 2);

	bb_destroy(&g_bb);
	if (g_failures == 0) {
		printf("ok\n");
		return 0;
	}
	fprintf(stderr, "%d failure(s)\n", g_failures);
	return 1;
}
