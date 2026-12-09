/*
 * p15e1 (Tue 15 Dec) — easy, 1-D DP. HackerRank style. Time box: 15 minutes.
 *
 * Ways up the boot stages
 *
 * A boot sequence has n stages. Each step advances 1 or 2 stages. Count the
 * distinct ways to reach stage n from stage 0, modulo 1000000007.
 *
 * Input
 *   n
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 10^7
 *
 * Sample
 *   4   -> 5      (1111 112 121 211 22)
 *
 * Hidden tests: n = 10^7 (plain recursion never finishes).
 *
 *   ./run.sh p15e1          ASAN=1 ./run.sh p15e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int climbWays(long long n)
{
	(void)n;
	return 0;
}

int main(void)
{
	long long n;

	if (scanf("%lld", &n) != 1)
		return 1;
	printf("%d\n", climbWays(n));
	return 0;
}
