/*
 * p11e1 (Fri 11 Dec) — easy, arrays / modulo. HackerRank style. Time box: 15 minutes.
 *
 * Rotate the ring buffer
 *
 * Rotate the array right by k positions in place (the last element moves to
 * the front, k times). Print the result.
 *
 * Input
 *   n k
 *   a[0] ... a[n-1]
 *
 * Output
 *   n integers on one line
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   0 <= k <= 10^18
 *   |a[i]| <= 10^9
 *
 * Sample
 *   5 2
 *   1 2 3 4 5
 *   -> 4 5 1 2 3
 *
 *   ./run.sh p11e1          ASAN=1 ./run.sh p11e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rotateRight(int n, int *a, long long k)
{
	(void)n;
	(void)a;
	(void)k;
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
	rotateRight(n, a, k);
	for (int i = 0; i < n; i++)
		printf("%d%c", a[i], i == n - 1 ? '\n' : ' ');
	free(a);
	return 0;
}
