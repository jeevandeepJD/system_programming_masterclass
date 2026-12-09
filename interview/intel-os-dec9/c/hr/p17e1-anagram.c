/*
 * p17e1 (Thu 17 Dec) — easy, counting. HackerRank style. Time box: 15 minutes.
 *
 * Same bytes, different order
 *
 * Return 1 if t is a rearrangement of s (same letters, same counts), else 0.
 *
 * Input
 *   s
 *   t
 *
 * Output
 *   1 or 0
 *
 * Constraints
 *   1 <= |s|, |t| <= 10^6, lowercase letters
 *
 * Sample
 *   listen silent -> 1
 *   rat car       -> 0
 *
 *   ./run.sh p17e1          ASAN=1 ./run.sh p17e1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isAnagram(const char *s, const char *t)
{
	(void)s;
	(void)t;
	return 0;
}

int main(void)
{
	char *s = malloc(1000002), *t = malloc(1000002);

	if (!s || !t || scanf("%1000000s %1000000s", s, t) != 2)
		return 1;
	printf("%d\n", isAnagram(s, t));
	free(t);
	free(s);
	return 0;
}
