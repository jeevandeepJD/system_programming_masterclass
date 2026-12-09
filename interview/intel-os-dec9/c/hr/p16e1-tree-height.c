/*
 * p16e1 (Wed 16 Dec) — easy, trees (parent array). HackerRank style. Time box: 25 minutes.
 *
 * Depth of the device tree
 *
 * A device tree has n nodes 0..n-1; parent[i] is the parent of node i, and the
 * root has parent -1. Return the height: the number of edges on the longest
 * path from the root down to a leaf.
 *
 * Input
 *   n
 *   parent[0] ... parent[n-1]
 *
 * Output
 *   one integer
 *
 * Constraints
 *   1 <= n <= 2*10^5, exactly one root, the input is a valid tree
 *
 * Sample
 *   5
 *   -1 0 0 1 3
 *   -> 3            (0 -> 1 -> 3 -> 4)
 *
 * Hidden tests: a single chain of 2*10^5 nodes.
 *
 *   ./run.sh p16e1          ASAN=1 ./run.sh p16e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int treeHeight(int n, int *parent)
{
	(void)n;
	(void)parent;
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
	printf("%d\n", treeHeight(n, a));
	free(a);
	return 0;
}
