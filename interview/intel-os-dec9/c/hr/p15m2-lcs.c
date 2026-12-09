/*
 * p15m2 (Tue 15 Dec) — medium, 2-D DP. HackerRank style. Time box: 40 minutes.
 *
 * Longest common trace
 *
 * Return the length of the longest common subsequence of two strings.
 *
 * Input
 *   a
 *   b
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= |a|, |b| <= 3000, lowercase letters
 *
 * Sample
 *   abcde
 *   ace
 *   -> 3
 *
 * Hidden tests: both strings of length 3000. A 3000 x 3000 int table on the
 * stack is about 36 MB; think about where it lives.
 *
 *   ./run.sh p15m2          ASAN=1 ./run.sh p15m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int lcs(const char *a, const char *b)
{
	(void)a;
	(void)b;
	return 0;
}

int main(void)
{
	static char a[3002], b[3002];

	if (scanf("%3000s %3000s", a, b) != 2)
		return 1;
	printf("%d\n", lcs(a, b));
	return 0;
}
