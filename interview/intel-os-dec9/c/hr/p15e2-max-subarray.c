/*
 * p15e2 (Tue 15 Dec) — easy, Kadane. HackerRank style. Time box: 15 minutes.
 *
 * Best stretch of power savings
 *
 * Return the largest sum of a non-empty contiguous subarray.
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
 *   9
 *   -2 1 -3 4 -1 2 1 -5 4
 *   -> 6
 *
 * Hidden tests: all negative; all 10^9.
 *
 *   ./run.sh p15e2          ASAN=1 ./run.sh p15e2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long maxSubarray(int n, int *a)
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
	printf("%lld\n", maxSubarray(n, a));
	free(a);
	return 0;
}
