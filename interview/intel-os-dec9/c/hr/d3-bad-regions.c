/*
 * Day 3 (Fri 4 Dec). HackerRank style. Time box: 35 minutes.
 *
 * Bad memory regions
 *
 * A memory test prints an r x c map. '1' is a failing cell, '0' is good.
 * Failing cells that touch up, down, left, or right belong to one region.
 * Return the number of regions.
 *
 * Input
 *   r c
 *   r lines of exactly c characters, each '0' or '1'
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= r, c <= 1000
 *
 * Sample
 *   4 5
 *   11000
 *   11000
 *   00100
 *   00011
 *   -> 3
 *
 * Hidden tests include a 1000 x 1000 map that is one region. A recursive
 * flood fill that goes a million calls deep will crash the stack.
 *
 *   ./run.sh d3
 */
#include <stdio.h>
#include <stdlib.h>

int countRegions(int r, int c, char **g)
{
	(void)r;
	(void)c;
	(void)g;
	return 0;
}

int main(void)
{
	int r, c;

	if (scanf("%d %d", &r, &c) != 2)
		return 1;
	char **g = malloc(sizeof(*g) * (size_t)r);
	if (!g)
		return 1;
	for (int i = 0; i < r; i++) {
		g[i] = malloc((size_t)c + 2);
		if (!g[i] || scanf("%s", g[i]) != 1)
			return 1;
	}
	printf("%d\n", countRegions(r, c, g));
	for (int i = 0; i < r; i++)
		free(g[i]);
	free(g);
	return 0;
}
