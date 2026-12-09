/*
 * p16e2 (Wed 16 Dec) — easy, bit manipulation. HackerRank style. Time box: 15 minutes.
 *
 * Reverse a register's bits
 *
 * For each 32-bit unsigned value, print the value whose bit 31 is the input's
 * bit 0, bit 30 is the input's bit 1, and so on.
 *
 * Input
 *   q
 *   x[0] ... x[q-1]
 *
 * Output
 *   q integers, one per line
 *
 * Constraints
 *   1 <= q <= 2*10^5
 *   0 <= x <= 4294967295
 *
 * Sample
 *   3
 *   1 2147483648 43261596
 *   -> 2147483648
 *      1
 *      964176192
 *
 *   ./run.sh p16e2          ASAN=1 ./run.sh p16e2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

uint32_t reverseBits(uint32_t x)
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
		uint32_t x;
		if (scanf("%" SCNu32, &x) != 1)
			return 1;
		printf("%" PRIu32 "\n", reverseBits(x));
	}
	return 0;
}
