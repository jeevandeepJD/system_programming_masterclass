/*
 * p14e2 (Mon 14 Dec) — easy, matrix traversal. HackerRank style. Time box: 25 minutes.
 *
 * Spiral memory dump
 *
 * Print the r x c matrix in clockwise spiral order, starting at the top-left
 * corner. Write the values to out[0..r*c-1].
 *
 * Input
 *   r c
 *   r lines of c integers
 *
 * Output
 *   r*c integers on one line
 *
 * Constraints
 *   1 <= r, c <= 1000
 *   |g[i][j]| <= 10^9
 *
 * Sample
 *   3 4
 *   1 2 3 4
 *   5 6 7 8
 *   9 10 11 12
 *   -> 1 2 3 4 8 12 11 10 9 5 6 7
 *
 *   ./run.sh p14e2          ASAN=1 ./run.sh p14e2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void spiral(int r, int c, int **g, int *out)
{
	(void)r;
	(void)c;
	(void)g;
	(void)out;
}

int main(void)
{
	int r, c;

	if (scanf("%d %d", &r, &c) != 2)
		return 1;
	int **g = malloc(sizeof(*g) * (size_t)r);
	int *out = malloc(sizeof(*out) * (size_t)r * (size_t)c);
	if (!g || !out)
		return 1;
	for (int i = 0; i < r; i++) {
		g[i] = malloc(sizeof(*g[i]) * (size_t)c);
		if (!g[i])
			return 1;
		for (int j = 0; j < c; j++)
			if (scanf("%d", &g[i][j]) != 1)
				return 1;
	}
	spiral(r, c, g, out);
	for (long i = 0; i < (long)r * c; i++)
		printf("%d%c", out[i], i == (long)r * c - 1 ? '\n' : ' ');
	for (int i = 0; i < r; i++)
		free(g[i]);
	free(g);
	free(out);
	return 0;
}
