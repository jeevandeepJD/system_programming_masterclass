/*
 * Day 5 (Sun 6 Dec). HackerRank style. Time box: 40 minutes.
 *
 * Frequency update broadcast
 *
 * n CPUs are numbered 1..n. A message from CPU u reaches CPU v after w
 * microseconds if there is a directed link u v w. CPU s starts the update
 * at time 0. Return the time when the last CPU receives it, or -1 if some
 * CPU never does.
 *
 * Input
 *   n m s
 *   m lines: u v w
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2000
 *   0 <= m <= 10^5
 *   0 <= w <= 10^7
 *   the same pair u v can appear more than once
 *
 * Sample
 *   4 3 2
 *   2 1 1
 *   2 3 1
 *   3 4 1
 *   -> 2
 *
 * Hidden tests include links with w = 0, duplicate links, and a chain of
 * 1999 links of 10^7 each. Check which type can hold that sum.
 *
 *   ./run.sh d5
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int u;
	int v;
	int w;
} link_t;

long long reachTime(int n, int m, int s, link_t *e)
{
	(void)n;
	(void)m;
	(void)s;
	(void)e;
	return 0;
}

int main(void)
{
	int n, m, s;

	if (scanf("%d %d %d", &n, &m, &s) != 3)
		return 1;
	link_t *e = malloc(sizeof(*e) * (size_t)(m ? m : 1));
	if (!e)
		return 1;
	for (int i = 0; i < m; i++)
		if (scanf("%d %d %d", &e[i].u, &e[i].v, &e[i].w) != 3)
			return 1;
	printf("%lld\n", reachTime(n, m, s, e));
	free(e);
	return 0;
}
