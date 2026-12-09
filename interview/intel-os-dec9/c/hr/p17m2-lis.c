/*
 * p17m2 (Thu 17 Dec) — medium, LIS in O(n log n). HackerRank style. Time box: 40 minutes.
 *
 * Longest rising frequency run
 *
 * Return the length of the longest strictly increasing subsequence of a
 * (not necessarily contiguous).
 *
 * Input
 *   n
 *   a[0] ... a[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   |a[i]| <= 10^9
 *
 * Sample
 *   8
 *   10 9 2 5 3 7 101 18
 *   -> 4             (2 3 7 18)
 *
 * Hidden tests: n = 2*10^5 (the O(n^2) DP is too slow).
 *
 *   ./run.sh p17m2          ASAN=1 ./run.sh p17m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int lis(int n, int *a)
{
	(void)n;
	(void)a;
	return 0;
}

int main(void)
{
	int n;

	if (scanf("%d", &n) != 1)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	printf("%d\n", lis(n, a));
	free(a);
	return 0;
}
