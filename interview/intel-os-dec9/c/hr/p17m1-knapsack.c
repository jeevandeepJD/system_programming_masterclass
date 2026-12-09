/*
 * p17m1 (Thu 17 Dec) — medium, 0/1 knapsack DP. HackerRank style. Time box: 40 minutes.
 *
 * Features in the boot budget
 *
 * n optional boot features each cost w[i] milliseconds and give value v[i].
 * Choose a subset (each at most once) with total cost <= W that maximizes the
 * total value.
 *
 * Input
 *   n W
 *   w[0] v[0]
 *   ...
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 100
 *   1 <= W <= 2*10^4
 *   1 <= w[i] <= 2*10^4
 *   1 <= v[i] <= 10^9
 *
 * Sample
 *   4 7
 *   1 1
 *   3 4
 *   4 5
 *   5 7
 *   -> 9             (3 + 4)
 *
 * Hidden tests: n = 100 (trying all subsets is 2^100); values overflow int.
 *
 *   ./run.sh p17m1          ASAN=1 ./run.sh p17m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long knapsack(int n, int W, int *w, int *v)
{
	(void)n;
	(void)W;
	(void)w;
	(void)v;
	return 0;
}

int main(void)
{
	int n, W;

	if (scanf("%d %d", &n, &W) != 2)
		return 1;
	int *w = malloc(sizeof(*w) * (size_t)n);
	int *v = malloc(sizeof(*v) * (size_t)n);
	if (!w || !v)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d %d", &w[i], &v[i]) != 2)
			return 1;
	printf("%lld\n", knapsack(n, W, w, v));
	free(v);
	free(w);
	return 0;
}
