/*
 * p16m2 (Wed 16 Dec) — medium, trie. HackerRank style. Time box: 45 minutes.
 *
 * Prefix lookup for sysfs paths
 *
 * Insert n lowercase words, then answer q queries: how many inserted words
 * start with the given prefix? (Duplicates count separately.) Implement
 * addWord and countPrefix with whatever structure you like; main calls
 * addWord n times, then countPrefix q times.
 *
 * Input
 *   n q
 *   n words
 *   q prefixes
 *
 * Output
 *   q integers, one per line
 *
 * Constraints
 *   1 <= n, q <= 10^5
 *   1 <= length <= 20, lowercase letters
 *   total characters <= 2*10^6
 *
 * Sample
 *   4 3
 *   cpu cpufreq cpuidle power
 *   cpu cpuf x
 *   -> 3
 *      1
 *      0
 *
 * Hidden tests: n = q = 10^5 (comparing every query with every word -> TLE).
 *
 *   ./run.sh p16m2          ASAN=1 ./run.sh p16m2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void addWord(const char *w)
{
	(void)w;
}

int countPrefix(const char *p)
{
	(void)p;
	return 0;
}

int main(void)
{
	int n, q;
	char buf[32];

	if (scanf("%d %d", &n, &q) != 2)
		return 1;
	for (int i = 0; i < n; i++) {
		if (scanf("%20s", buf) != 1)
			return 1;
		addWord(buf);
	}
	for (int i = 0; i < q; i++) {
		if (scanf("%20s", buf) != 1)
			return 1;
		printf("%d\n", countPrefix(buf));
	}
	return 0;
}
