/*
 * p13m1 (Sun 13 Dec) — medium, hashing / sorting / heap. HackerRank style. Time box: 40 minutes.
 *
 * Top-k noisy interrupts
 *
 * a holds IRQ numbers, one per interrupt. Print the k most frequent IRQ
 * numbers, most frequent first; break ties by the smaller IRQ number first.
 *
 * Input
 *   n k
 *   a[0] ... a[n-1]
 *
 * Output
 *   k integers on one line
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   1 <= k <= number of distinct values
 *   0 <= a[i] <= 10^9
 *
 * Sample
 *   8 2
 *   5 3 5 1 3 5 9 3
 *   -> 3 5            (both appear 3 times; 3 < 5)
 *
 * Hidden tests: almost all values distinct.
 *
 *   ./run.sh p13m1          ASAN=1 ./run.sh p13m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void topK(int n, int *a, int k, int *out)
{
	(void)n;
	(void)a;
	(void)k;
	(void)out;
}

int main(void)
{
	int n, k;

	if (scanf("%d %d", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	int *out = malloc(sizeof(*out) * (size_t)k);
	if (!a || !out)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	topK(n, a, k, out);
	for (int i = 0; i < k; i++)
		printf("%d%c", out[i], i == k - 1 ? '\n' : ' ');
	free(out);
	free(a);
	return 0;
}
