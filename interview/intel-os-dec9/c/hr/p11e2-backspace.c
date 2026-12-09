/*
 * p11e2 (Fri 11 Dec) — easy, stack. HackerRank style. Time box: 15 minutes.
 *
 * Serial console backspaces
 *
 * A serial console logs keystrokes. Lowercase letters are typed, '#' is a
 * backspace (it deletes the previous character; on an empty line it does
 * nothing). Return the final line as a new heap string (main frees it).
 * main prints EMPTY if the result is "".
 *
 * Input
 *   s                            (lowercase letters and '#')
 *
 * Output
 *   the final line, or EMPTY
 *
 * Constraints
 *   1 <= |s| <= 10^6
 *
 * Sample
 *   ab#c##d    -> d
 *   ##         -> EMPTY
 *
 *   ./run.sh p11e2          ASAN=1 ./run.sh p11e2
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *applyBackspaces(const char *s)
{
	(void)s;
	return NULL;
}

int main(void)
{
	char *s = malloc(1000002);

	if (!s || scanf("%1000000s", s) != 1)
		return 1;
	char *r = applyBackspaces(s);
	puts(r && r[0] ? r : "EMPTY");
	free(r);
	free(s);
	return 0;
}
