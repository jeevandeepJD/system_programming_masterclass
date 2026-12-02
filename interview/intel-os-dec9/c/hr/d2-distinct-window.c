/*
 * Day 2 (Thu 3 Dec). HackerRank style. Time box: 35 minutes.
 *
 * Quiet stretch in the kernel log
 *
 * The log is a sequence of n error codes. Return the length of the longest
 * contiguous stretch that contains at most k distinct codes.
 *
 * Input
 *   n k
 *   a[0] a[1] ... a[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 10^5
 *   0 <= k <= n
 *   0 <= a[i] <= 10^6
 *
 * Sample
 *   7 2
 *   1 2 1 2 3 3 4      "1 2 1 2" has two distinct codes
 *   -> 4
 *
 * Hidden tests include k = 0, k larger than the number of distinct codes,
 * and n = 10^5. An O(n^2) loop will not finish.
 *
 *   ./run.sh d2
 */
#include <stdio.h>
#include <stdlib.h>

int longestWindow(int n, int k, int *a)
{
	(void)n;
	(void)k;
	(void)a;
	return 0;
}

int main(void)
{
	int n, k;

	if (scanf("%d %d", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	printf("%d\n", longestWindow(n, k, a));
	free(a);
	return 0;
}
