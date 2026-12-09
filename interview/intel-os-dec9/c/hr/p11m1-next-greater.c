/*
 * p11m1 (Fri 11 Dec) — medium, monotonic stack. HackerRank style. Time box: 35 minutes.
 *
 * Next hotter sensor
 *
 * For each reading a[i], find the first reading to its right that is strictly
 * greater. Write that value to out[i], or -1 if there is none.
 *
 * Input
 *   n
 *   a[0] ... a[n-1]
 *
 * Output
 *   n integers on one line
 *
 * Constraints
 *   1 <= n <= 10^5
 *   |a[i]| <= 10^9
 *
 * Sample
 *   6
 *   2 7 3 5 4 6
 *   -> 7 -1 5 6 6 -1
 *
 * Hidden tests include a strictly decreasing array of maximum length.
 *
 *   ./run.sh p11m1          ASAN=1 ./run.sh p11m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void nextGreater(int n, int *a, int *out)
{
	(void)n;
	(void)a;
	(void)out;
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
	int *out = malloc(sizeof(*out) * (size_t)n);
	if (!out)
		return 1;
	nextGreater(n, a, out);
	for (int i = 0; i < n; i++)
		printf("%d%c", out[i], i == n - 1 ? '\n' : ' ');
	free(out);
	free(a);
	return 0;
}
