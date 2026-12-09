/*
 * p12m2 (Sat 12 Dec) — medium, sorting / sweep. HackerRank style. Time box: 35 minutes.
 *
 * Minimum test benches
 *
 * Each test job i occupies a bench for [s[i], e[i]) (it ends at e[i], so a job
 * starting at e[i] can reuse that bench). Return the minimum number of benches
 * so no two overlapping jobs share one.
 *
 * Input
 *   n
 *   s[0] e[0]
 *   ...
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   0 <= s[i] < e[i] <= 10^9
 *
 * Sample
 *   4
 *   0 30
 *   5 10
 *   10 20
 *   15 25
 *   -> 3
 *
 *   ./run.sh p12m2          ASAN=1 ./run.sh p12m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int minRooms(int n, int *s, int *e)
{
	(void)n;
	(void)s;
	(void)e;
	return 0;
}

int main(void)
{
	int n;

	if (scanf("%d", &n) != 1)
		return 1;
	int *s = malloc(sizeof(*s) * (size_t)n);
	int *e = malloc(sizeof(*e) * (size_t)n);
	if (!s || !e)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d %d", &s[i], &e[i]) != 2)
			return 1;
	printf("%d\n", minRooms(n, s, e));
	free(e);
	free(s);
	return 0;
}
