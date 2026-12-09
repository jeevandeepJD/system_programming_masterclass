/*
 * p17e2 (Thu 17 Dec) — easy, Boyer-Moore voting. HackerRank style. Time box: 15 minutes.
 *
 * The dominant error code
 *
 * One error code appears more than n/2 times in a. Return it.
 *
 * Input
 *   n
 *   a[0] ... a[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   |a[i]| <= 10^9, a majority element always exists
 *
 * Sample
 *   7
 *   2 2 1 1 1 2 2
 *   -> 2
 *
 * Can you do it in O(n) time and O(1) extra memory?
 *
 *   ./run.sh p17e2          ASAN=1 ./run.sh p17e2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int majority(int n, int *a)
{
	(void)n;
	(void)a;
	return 0;
}

int main(void)
{
	int n;

	if (scanf("%d", &n) != 1)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	printf("%d\n", majority(n, a));
	free(a);
	return 0;
}
