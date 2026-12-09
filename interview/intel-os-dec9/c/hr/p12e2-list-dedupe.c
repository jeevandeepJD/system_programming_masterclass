/*
 * p12e2 (Sat 12 Dec) — easy, linked list. HackerRank style. Time box: 20 minutes.
 *
 * Dedupe a sorted IRQ list
 *
 * main builds a singly linked list from n sorted values. Remove duplicate
 * values so each appears once, free every removed node, and return the head.
 *
 * Input
 *   n
 *   v[0] ... v[n-1]              (sorted ascending)
 *
 * Output
 *   the remaining values on one line
 *
 * Constraints
 *   1 <= n <= 2*10^5
 *   |v[i]| <= 10^9
 *
 * Sample
 *   6
 *   1 1 2 3 3 3
 *   -> 1 2 3
 *
 * Run with ASAN=1 too: a removed node you forget to free is a leak.
 *
 *   ./run.sh p12e2          ASAN=1 ./run.sh p12e2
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

struct node *dedupe(struct node *head)
{
	return head;
}

int main(void)
{
	int n;

	if (scanf("%d", &n) != 1)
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
	head = dedupe(head);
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
