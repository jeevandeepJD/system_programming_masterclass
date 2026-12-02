/*
 * Day 7 (Tue 8 Dec). Mock. 45 minutes, no hints, do not open before then.
 *
 * LRU page faults
 *
 * Physical memory holds f frames and starts empty. The CPU touches pages
 * in the order given. A touch of a page that is not resident is a fault:
 * the page is loaded, and if all f frames are full, the least recently
 * used resident page is evicted first. Return the number of faults.
 *
 * Input
 *   f n
 *   p[0] p[1] ... p[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= f <= 10^5
 *   1 <= n <= 2 * 10^5
 *   0 <= p[i] <= 10^6
 *
 * Sample
 *   3 20
 *   7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1
 *   -> 12
 *
 * Hidden tests use f = 10^5. Scanning the frames on every touch is
 * O(n * f) and will time out.
 *
 *   ./run.sh d7
 */
#include <stdio.h>
#include <stdlib.h>

long long lruFaults(int f, int n, int *p)
{
	(void)f;
	(void)n;
	(void)p;
	return 0;
}

int main(void)
{
	int f, n;

	if (scanf("%d %d", &f, &n) != 2)
		return 1;
	int *p = malloc(sizeof(*p) * (size_t)n);
	if (!p)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &p[i]) != 1)
			return 1;
	printf("%lld\n", lruFaults(f, n, p));
	free(p);
	return 0;
}
