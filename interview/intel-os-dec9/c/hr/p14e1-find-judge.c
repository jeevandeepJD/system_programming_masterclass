/*
 * p14e1 (Mon 14 Dec) — easy, graph degrees. HackerRank style. Time box: 15 minutes.
 *
 * Find the root of trust
 *
 * n nodes are labelled 1..n. Each of the m pairs (a, b) means "a trusts b".
 * The root of trust is trusted by every other node and trusts nobody. Return
 * its label, or -1 if there is none.
 *
 * Input
 *   n m
 *   a[0] b[0]
 *   ...
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   0 <= m <= 2*10^5, no self-trust, no repeated pairs
 *
 * Sample
 *   3 2
 *   1 3
 *   2 3
 *   -> 3
 *
 *   ./run.sh p14e1          ASAN=1 ./run.sh p14e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int findJudge(int n, int m, int *a, int *b)
{
	(void)n;
	(void)m;
	(void)a;
	(void)b;
	return -1;
}

int main(void)
{
	int n, m;

	if (scanf("%d %d", &n, &m) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)(m + 1));
	int *b = malloc(sizeof(*b) * (size_t)(m + 1));
	if (!a || !b)
		return 1;
	for (int i = 0; i < m; i++)
		if (scanf("%d %d", &a[i], &b[i]) != 2)
			return 1;
	printf("%d\n", findJudge(n, m, a, b));
	free(b);
	free(a);
	return 0;
}
