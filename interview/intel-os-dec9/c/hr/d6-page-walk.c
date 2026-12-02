/*
 * Day 6 (Mon 7 Dec). HackerRank style. Time box: 30 minutes.
 *
 * Page-table indexes
 *
 * For each query you get the paging mode (4 or 5) and a 64-bit virtual
 * address in hex. x86-64 4K pages, 9 bits per level, 12-bit offset.
 *
 *   mode 4: canonical if bits 63..47 are all 0 or all 1.
 *           print  pgd pud pmd pte offset
 *   mode 5: canonical if bits 63..56 are all 0 or all 1.
 *           print  pgd p4d pud pmd pte offset
 *
 * Indexes and offset in decimal, separated by one space. If the address
 * is not canonical, print NONCANONICAL instead.
 *
 * Input
 *   q
 *   q lines: mode address        (address like 0x00007f1234567abc)
 *
 * Output
 *   q lines
 *
 * Constraints
 *   1 <= q <= 10^5
 *
 * Sample
 *   3
 *   4 0x00007f1234567abc
 *   4 0x0000800000000000
 *   5 0x0000800000000000
 *   -> 254 72 418 359 2748
 *   -> NONCANONICAL
 *   -> 0 256 0 0 0 0
 *
 * Hidden tests include kernel-half addresses like 0xffff888000001abc.
 * A shift of a signed or 32-bit value will give the wrong answer there.
 *
 *   ./run.sh d6
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/*
 * Return 0 if addr is not canonical. Otherwise fill idx[0..mode-1] from
 * the top level down, set *off, and return 1.
 */
int pageWalk(int mode, uint64_t addr, unsigned idx[5], unsigned *off)
{
	(void)mode;
	(void)addr;
	(void)idx;
	*off = 0;
	return 0;
}

int main(void)
{
	int q;

	if (scanf("%d", &q) != 1)
		return 1;
	while (q--) {
		int mode;
		char s[32];
		unsigned idx[5], off;

		if (scanf("%d %31s", &mode, s) != 2)
			return 1;
		if (!pageWalk(mode, strtoull(s, NULL, 16), idx, &off)) {
			printf("NONCANONICAL\n");
			continue;
		}
		for (int i = 0; i < mode; i++)
			printf("%u ", idx[i]);
		printf("%u\n", off);
	}
	return 0;
}
