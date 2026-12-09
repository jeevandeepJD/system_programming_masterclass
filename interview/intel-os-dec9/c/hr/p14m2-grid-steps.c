/*
 * p14m2 (Mon 14 Dec) — medium, BFS on a grid. HackerRank style. Time box: 40 minutes.
 *
 * Shortest route on the board
 *
 * A PCB grid has free cells '.', blocked cells '#', one start 'S' and one end
 * 'E'. Moving up/down/left/right to a non-blocked cell costs 1 step. Return the
 * minimum number of steps from S to E, or -1 if E is unreachable.
 *
 * Input
 *   r c
 *   r lines of c characters
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= r, c <= 1000
 *
 * Sample
 *   3 4
 *   S.#.
 *   ..#E
 *   ....
 *   -> 6
 *
 * Hidden tests: 1000 x 1000 with a long snake path (recursive DFS will crash).
 *
 *   ./run.sh p14m2          ASAN=1 ./run.sh p14m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int minSteps(int r, int c, char **g)
{
	(void)r;
	(void)c;
	(void)g;
	return -1;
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
		g[i] = malloc((size_t)c + 1);
		if (!g[i] || scanf("%s", g[i]) != 1)
			return 1;
	}
	printf("%d\n", minSteps(r, c, g));
	for (int i = 0; i < r; i++)
		free(g[i]);
	free(g);
	return 0;
}
