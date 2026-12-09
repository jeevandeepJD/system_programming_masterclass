/*
 * p10m2 (Thu 10 Dec) — medium, prefix sums + hash table. HackerRank style. Time box: 40 minutes.
 *
 * Exact energy windows
 *
 * Count the contiguous subarrays of a whose sum is exactly k.
 *
 * Input
 *   n k
 *   a[0] ... a[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   -10^4 <= a[i] <= 10^4
 *   -10^9 <= k <= 10^9
 *
 * Sample
 *   5 3
 *   1 2 1 -1 3     -> [1 2] [2 1] [1 2 1 -1] [1 -1 3] [3]
 *   -> 5
 *
 * You need your own hash table in C (or sort the prefix sums).
 *
 *   ./run.sh p10m2          ASAN=1 ./run.sh p10m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long countSubarrays(int n, int *a, long long k)
{
	(void)n;
	(void)a;
	(void)k;
	return 0;
}

int main(void)
{
	int n;
	long long k;

	if (scanf("%d %lld", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	printf("%lld\n", countSubarrays(n, a, k));
	free(a);
	return 0;
}
