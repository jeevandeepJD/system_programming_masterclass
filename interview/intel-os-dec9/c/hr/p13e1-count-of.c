/*
 * p13e1 (Sun 13 Dec) — easy, binary search (bounds). HackerRank style. Time box: 20 minutes.
 *
 * How many at this frequency
 *
 * a is sorted ascending. Answer q queries: how many times does x appear in a?
 * countOf is called once per query.
 *
 * Input
 *   n q
 *   a[0] ... a[n-1]
 *   x[0] ... x[q-1]
 *
 * Output
 *   q integers, one per line
 *
 * Constraints
 *   1 <= n, q <= 2*10^5
 *   |a[i]|, |x| <= 10^9
 *
 * Sample
 *   6 3
 *   1 2 2 2 5 9
 *   2 3 9
 *   -> 3
 *      0
 *      1
 *
 *   ./run.sh p13e1          ASAN=1 ./run.sh p13e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int countOf(int n, int *a, int x)
{
	(void)n;
	(void)a;
	(void)x;
	return 0;
}

int main(void)
{
	int n, q;

	if (scanf("%d %d", &n, &q) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	while (q--) {
		int x;
		if (scanf("%d", &x) != 1)
			return 1;
		printf("%d\n", countOf(n, a, x));
	}
	free(a);
	return 0;
}
