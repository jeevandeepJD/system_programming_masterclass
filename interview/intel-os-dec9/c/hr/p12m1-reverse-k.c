/*
 * p12m1 (Sat 12 Dec) — medium, linked list pointers. HackerRank style. Time box: 35 minutes.
 *
 * Reverse packets in groups
 *
 * Reverse the list in groups of k nodes. A final group shorter than k stays in
 * its original order. Relink the existing nodes; do not allocate new ones.
 *
 * Input
 *   n k
 *   v[0] ... v[n-1]
 *
 * Output
 *   the values after regrouping, on one line
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   1 <= k <= n
 *   |v[i]| <= 10^9
 *
 * Sample
 *   7 3
 *   1 2 3 4 5 6 7
 *   -> 3 2 1 6 5 4 7
 *
 *   ./run.sh p12m1          ASAN=1 ./run.sh p12m1
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
	int val;
	struct node *next;
};

struct node *reverseK(struct node *head, int k)
{
	(void)k;
	return head;
}

int main(void)
{
	int n, k;

	if (scanf("%d %d", &n, &k) != 2)
		return 1;
	struct node *head = NULL, **tail = &head;
	for (int i = 0; i < n; i++) {
		struct node *nd = malloc(sizeof(*nd));
		if (!nd || scanf("%d", &nd->val) != 1)
			return 1;
		nd->next = NULL;
		*tail = nd;
		tail = &nd->next;
	}
	head = reverseK(head, k);
	if (!head)
		puts("EMPTY");
	for (struct node *p = head; p; p = p->next)
		printf("%d%c", p->val, p->next ? ' ' : '\n');
	while (head) {
		struct node *nx = head->next;
		free(head);
		head = nx;
	}
	return 0;
}
