/*
 * Day 1 (Wed 2 Dec). HackerRank style. Time box: 35 minutes.
 *
 * Batch jobs on a cluster
 *
 * n CPUs run in parallel. CPU i finishes one job every t[i] seconds and
 * starts the next job immediately. Return the minimum number of seconds
 * needed to finish m jobs in total.
 *
 * Input
 *   n m
 *   t[0] t[1] ... t[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 10^5
 *   1 <= t[i] <= 10^9
 *   1 <= m <= 10^9
 *
 * Sample
 *   3 7          at 8 s: 8/2 + 8/3 + 8/7 = 4 + 2 + 1 = 7 jobs
 *   2 3 7        at 7 s only 6, so the answer is 8
 *   -> 8
 *
 * Hidden tests include a large m with a slow CPU, and one fast CPU next
 * to many others. Read the constraints before choosing a type.
 *
 *   ./run.sh d1
 */
#include <stdio.h>
#include <stdlib.h>

long long minTime(int n, int *t, long long m)
{
	int min_t = t[0];
	for (int i = 1; i < n; i++)
		if (t[i] < min_t)
			min_t = t[i];

	long long lo = 1, hi = (long long)min_t * m;

	while (lo < hi) {
		long long mid = lo + (hi - lo) / 2;
		long long jobs = 0;
		for (int i = 0; i < n; i++) {
			jobs += mid / t[i];
			if (jobs >= m)
				break;
		}

		if (jobs >= m)
			hi = mid;
		else
			lo = mid + 1;
	}

	return lo;
}

int main(void)
{
	int n;
	long long m;

	if (scanf("%d %lld", &n, &m) != 2)
		return 1;
	int *t = malloc(sizeof(*t) * (size_t)n);
	if (!t)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &t[i]) != 1)
			return 1;
	printf("%lld\n", minTime(n, t, m));
	free(t);
	return 0;
}
