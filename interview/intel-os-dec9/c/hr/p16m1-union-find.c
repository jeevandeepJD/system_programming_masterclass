/*
 * p16m1 (Wed 16 Dec) — medium, union-find (DSU). HackerRank style. Time box: 35 minutes.
 *
 * Merging power domains
 *
 * n power domains start separate. Each of q operations merges the domains
 * containing a and b (they may already be merged). After each operation, write
 * the current number of separate groups to out[i].
 *
 * Input
 *   n q
 *   a[0] b[0]
 *   ...                          (1-based labels)
 *
 * Output
 *   q integers, one per line
 *
 * Constraints
 *   1 <= n, q <= 2*10^5
 *
 * Sample
 *   5 4
 *   1 2
 *   3 4
 *   2 1
 *   1 4
 *   -> 4
 *      3
 *      3
 *      2
 *
 * Hidden tests: a long chain of merges (no path compression -> TLE).
 *
 *   ./run.sh p16m1          ASAN=1 ./run.sh p16m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void groupsAfter(int n, int q, int *a, int *b, int *out)
{
	(void)n;
	(void)q;
	(void)a;
	(void)b;
	(void)out;
}

int main(void)
{
	int n, q;

	if (scanf("%d %d", &n, &q) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)q);
	int *b = malloc(sizeof(*b) * (size_t)q);
	int *out = malloc(sizeof(*out) * (size_t)q);
	if (!a || !b || !out)
		return 1;
	for (int i = 0; i < q; i++)
		if (scanf("%d %d", &a[i], &b[i]) != 2)
			return 1;
	groupsAfter(n, q, a, b, out);
	for (int i = 0; i < q; i++)
		printf("%d\n", out[i]);
	free(out);
	free(b);
	free(a);
	return 0;
}
