/*
 * p15m1 (Tue 15 Dec) — medium, unbounded DP. HackerRank style. Time box: 35 minutes.
 *
 * Fewest power credits
 *
 * Credit denominations c[0..n-1] are available in unlimited quantity. Return
 * the fewest credits that sum exactly to amount, or -1 if impossible.
 *
 * Input
 *   n amount
 *   c[0] ... c[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 50
 *   0 <= amount <= 5*10^4
 *   1 <= c[i] <= 5*10^4
 *
 * Sample
 *   3 11
 *   1 2 5
 *   -> 3           (5 + 5 + 1)
 *
 * Hidden tests: greedy (largest coin first) gives the wrong answer.
 *
 *   ./run.sh p15m1          ASAN=1 ./run.sh p15m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int minCoins(int n, int *c, int amount)
{
	(void)n;
	(void)c;
	(void)amount;
	return -1;
}

int main(void)
{
	int n, amount;

	if (scanf("%d %d", &n, &amount) != 2)
		return 1;
	int *c = malloc(sizeof(*c) * (size_t)n);
	if (!c)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &c[i]) != 1)
			return 1;
	printf("%d\n", minCoins(n, c, amount));
	free(c);
	return 0;
}
