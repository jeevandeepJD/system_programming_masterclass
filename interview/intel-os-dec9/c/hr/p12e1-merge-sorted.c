/*
 * p12e1 (Sat 12 Dec) — easy, two pointers. HackerRank style. Time box: 15 minutes.
 *
 * Merge two sorted logs
 *
 * Two log files have timestamps sorted ascending. Merge them into one sorted
 * sequence in out[0..n+m-1].
 *
 * Input
 *   n m
 *   a[0] ... a[n-1]
 *   b[0] ... b[m-1]
 *
 * Output
 *   n+m integers on one line
 *
 * Constraints
 *   1 <= n, m <= 10^5
 *   |a[i]|, |b[i]| <= 10^9, each array sorted ascending
 *
 * Sample
 *   3 4
 *   1 4 9
 *   2 4 5 10
 *   -> 1 2 4 4 5 9 10
 *
 *   ./run.sh p12e1          ASAN=1 ./run.sh p12e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mergeSorted(int n, int *a, int m, int *b, int *out)
{
	(void)n;
	(void)a;
	(void)m;
	(void)b;
	(void)out;
}

int main(void)
{
	int n, m;

	if (scanf("%d %d", &n, &m) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	int *b = malloc(sizeof(*b) * (size_t)m);
	int *out = malloc(sizeof(*out) * ((size_t)n + (size_t)m));
	if (!a || !b || !out)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	for (int i = 0; i < m; i++)
		if (scanf("%d", &b[i]) != 1)
			return 1;
	mergeSorted(n, a, m, b, out);
	for (int i = 0; i < n + m; i++)
		printf("%d%c", out[i], i == n + m - 1 ? '\n' : ' ');
	free(out);
	free(b);
	free(a);
	return 0;
}
