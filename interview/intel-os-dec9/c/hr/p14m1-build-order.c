/*
 * p14m1 (Mon 14 Dec) — medium, topological sort + heap. HackerRank style. Time box: 40 minutes.
 *
 * Module load order
 *
 * n kernel modules are numbered 1..n. Each of the m pairs (a, b) means module
 * a must load before module b. Write a valid load order to out[] and return n;
 * if several orders are valid, use the lexicographically smallest one. If the
 * dependencies have a cycle, return -1 (main prints CYCLE).
 *
 * Input
 *   n m
 *   a[0] b[0]
 *   ...
 *
 * Output
 *   n integers on one line, or CYCLE
 *
 * Constraints
 *   1 <= n <= 10^5
 *   0 <= m <= 2*10^5
 *
 * Sample
 *   5 4
 *   1 3
 *   2 3
 *   3 5
 *   4 5
 *   -> 1 2 3 4 5
 *
 * Needs adjacency lists and a min-heap you write yourself.
 *
 *   ./run.sh p14m1          ASAN=1 ./run.sh p14m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int buildOrder(int n, int m, int *a, int *b, int *out)
{
	(void)n;
	(void)m;
	(void)a;
	(void)b;
	(void)out;
	return -1;
}

int main(void)
{
	int n, m;

	if (scanf("%d %d", &n, &m) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)(m + 1));
	int *b = malloc(sizeof(*b) * (size_t)(m + 1));
	int *out = malloc(sizeof(*out) * (size_t)n);
	if (!a || !b || !out)
		return 1;
	for (int i = 0; i < m; i++)
		if (scanf("%d %d", &a[i], &b[i]) != 2)
			return 1;
	int k = buildOrder(n, m, a, b, out);
	if (k < 0)
		puts("CYCLE");
	for (int i = 0; i < k; i++)
		printf("%d%c", out[i], i == k - 1 ? '\n' : ' ');
	free(out);
	free(b);
	free(a);
	return 0;
}
