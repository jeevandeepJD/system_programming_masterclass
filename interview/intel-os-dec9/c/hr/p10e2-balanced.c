/*
 * p10e2 (Thu 10 Dec) — easy, stack. HackerRank style. Time box: 15 minutes.
 *
 * Balanced config brackets
 *
 * A config line contains only the characters ( ) [ ] { }. Return 1 if every
 * bracket is closed by the matching type in the right order, else 0.
 *
 * Input
 *   s                            (one line, no spaces)
 *
 * Output
 *   1 or 0
 *
 * Constraints
 *   1 <= |s| <= 10^6
 *
 * Sample
 *   ([]{()})  -> 1
 *   ([)]      -> 0
 *
 * Hidden tests include very deep nesting.
 *
 *   ./run.sh p10e2          ASAN=1 ./run.sh p10e2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isBalanced(const char *s)
{
	(void)s;
	return 0;
}

int main(void)
{
	char *s = malloc(1000002);

	if (!s || scanf("%1000000s", s) != 1)
		return 1;
	printf("%d\n", isBalanced(s));
	free(s);
	return 0;
}
