/*
 * p10e1 (Thu 10 Dec) — easy, bit manipulation. HackerRank style. Time box: 15 minutes.
 *
 * Status register audit
 *
 * A board has n 64-bit status registers. Return the total number of bits that
 * are set (1) across all of them.
 *
 * Input
 *   n
 *   r[0] r[1] ... r[n-1]        (unsigned 64-bit)
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   0 <= r[i] <= 18446744073709551615
 *
 * Sample
 *   3
 *   7 0 18446744073709551615    -> 3 + 0 + 64
 *   -> 67
 *
 *   ./run.sh p10e1          ASAN=1 ./run.sh p10e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long totalSetBits(int n, unsigned long long *r)
{
	(void)n;
	(void)r;
	return 0;
}

int main(void)
{
	int n;

	if (scanf("%d", &n) != 1)
		return 1;
	unsigned long long *r = malloc(sizeof(*r) * (size_t)n);
	if (!r)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%llu", &r[i]) != 1)
			return 1;
	printf("%lld\n", totalSetBits(n, r));
	free(r);
	return 0;
}
