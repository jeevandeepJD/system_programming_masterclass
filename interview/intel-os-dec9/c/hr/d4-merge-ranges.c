/*
 * Day 4 (Sat 5 Dec). HackerRank style. Time box: 35 minutes.
 *
 * Private guest ranges
 *
 * A guest marks n page ranges private. Range i covers pages l[i] through
 * r[i], both inclusive. Ranges may overlap, and ranges that touch
 * (one ends at p, the next starts at p + 1) join into one.
 * Return the number of ranges after joining and the total number of
 * private pages.
 *
 * Input
 *   n
 *   n lines: l r
 *
 * Output
 *   count pages
 *
 * Constraints
 *   1 <= n <= 10^5
 *   0 <= l <= r <= 10^15
 *   ranges are not sorted
 *
 * Sample
 *   4
 *   1 3
 *   2 6            [1,6] and [8,12]: 6 + 5 pages
 *   8 10
 *   11 12
 *   -> 2 11
 *
 * Hidden tests include 10^5 unsorted ranges and values near 10^15.
 * Check what your qsort comparator returns, not only the merge loop.
 *
 *   ./run.sh d4
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	long long l;
	long long r;
} range_t;

/* Store the joined range count in *count and return the total pages. */
long long mergeRanges(int n, range_t *v, int *count)
{
	(void)n;
	(void)v;
	*count = 0;
	return 0;
}

int main(void)
{
	int n, count;

	if (scanf("%d", &n) != 1)
		return 1;
	range_t *v = malloc(sizeof(*v) * (size_t)n);
	if (!v)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%lld %lld", &v[i].l, &v[i].r) != 2)
			return 1;
	long long pages = mergeRanges(n, v, &count);
	printf("%d %lld\n", count, pages);
	free(v);
	return 0;
}
