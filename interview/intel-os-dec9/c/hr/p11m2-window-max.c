/*
 * p11m2 (Fri 11 Dec) — medium, deque. HackerRank style. Time box: 40 minutes.
 *
 * Peak load per window
 *
 * For every window of k consecutive samples, report the maximum. There are
 * n-k+1 windows; write them to out[0..n-k].
 *
 * Input
 *   n k
 *   a[0] ... a[n-1]
 *
 * Output
 *   n-k+1 integers on one line
 *
 * Constraints
 *   1 <= k <= n <= 10^5
 *   |a[i]| <= 10^9
 *
 * Sample
 *   8 3
 *   1 3 -1 -3 5 3 6 7
 *   -> 3 3 5 5 6 7
 *
 * Hidden tests: k = n/2 with n at the limit.
 *
 *   ./run.sh p11m2          ASAN=1 ./run.sh p11m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void windowMax(int n, int k, int *a, int *out)
{
	(void)n;
	(void)k;
	(void)a;
	(void)out;
}

int main(void)
{
	int n, k;

	if (scanf("%d %d", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	int *out = malloc(sizeof(*out) * (size_t)(n - k + 1));
	if (!a || !out)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	windowMax(n, k, a, out);
	for (int i = 0; i <= n - k; i++)
		printf("%d%c", out[i], i == n - k ? '\n' : ' ');
	free(out);
	free(a);
	return 0;
}
