/*
 * p13m2 (Sun 13 Dec) — medium, binary search on the answer. HackerRank style. Time box: 40 minutes.
 *
 * Firmware batches in d days
 *
 * Firmware images must be flashed in the given order; w[i] is the size of
 * image i. Each day the programmer flashes a prefix of the remaining images
 * whose total size is at most its capacity C. Return the minimum C that
 * finishes all n images within d days.
 *
 * Input
 *   n d
 *   w[0] ... w[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= d <= n <= 2*10^5
 *   1 <= w[i] <= 10^9
 *
 * Sample
 *   10 5
 *   1 2 3 4 5 6 7 8 9 10
 *   -> 15             (1..5 | 6 7 | 8 | 9 | 10)
 *
 *   ./run.sh p13m2          ASAN=1 ./run.sh p13m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long shipCapacity(int n, int *w, int d)
{
	(void)n;
	(void)w;
	(void)d;
	return 0;
}

int main(void)
{
	int n, d;

	if (scanf("%d %d", &n, &d) != 2)
		return 1;
	int *w = malloc(sizeof(*w) * (size_t)n);
	if (!w)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &w[i]) != 1)
			return 1;
	printf("%lld\n", shipCapacity(n, w, d));
	free(w);
	return 0;
}
