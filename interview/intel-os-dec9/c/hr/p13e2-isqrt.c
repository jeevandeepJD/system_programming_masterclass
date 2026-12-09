/*
 * p13e2 (Sun 13 Dec) — easy, binary search / overflow. HackerRank style. Time box: 20 minutes.
 *
 * Integer square root
 *
 * For each query x, print floor(sqrt(x)) exactly.
 *
 * Input
 *   q
 *   x[0] ... x[q-1]              (unsigned 64-bit)
 *
 * Output
 *   q integers, one per line
 *
 * Constraints
 *   1 <= q <= 10^5
 *   0 <= x <= 10^18
 *
 * Sample
 *   4
 *   0 15 16 1000000000000000000
 *   -> 0
 *      3
 *      4
 *      1000000000
 *
 * Hidden tests: perfect squares minus one near 10^18 (sqrt() in double is not exact).
 *
 *   ./run.sh p13e2          ASAN=1 ./run.sh p13e2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned long long isqrt(unsigned long long x)
{
	(void)x;
	return 0;
}

int main(void)
{
	int q;

	if (scanf("%d", &q) != 1)
		return 1;
	while (q--) {
		unsigned long long x;
		if (scanf("%llu", &x) != 1)
			return 1;
		printf("%llu\n", isqrt(x));
	}
	return 0;
}
