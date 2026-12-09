/*
 * p10m1 (Thu 10 Dec) — medium, sorting / two pointers / hashing. HackerRank style. Time box: 35 minutes.
 *
 * Matching power budgets
 *
 * Each of n devices has a power value a[i]. Count pairs (i, j) with i < j such
 * that a[i] + a[j] == k.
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
 *   -10^9 <= a[i] <= 10^9
 *   -2*10^9 <= k <= 2*10^9
 *
 * Sample
 *   5 6
 *   1 5 3 3 7      -> (1,5) (3,3)
 *   -> 2
 *
 * Hidden tests: all values equal, large magnitudes, n at the limit.
 *
 *   ./run.sh p10m1          ASAN=1 ./run.sh p10m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long countPairs(int n, int *a, long long k)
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
	printf("%lld\n", countPairs(n, a, k));
	free(a);
	return 0;
}
