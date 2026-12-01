/*
 * Drill 1. Time box: 25 minutes.
 *
 * Singly linked list. Implement the four functions below.
 * Do not use recursion. The only headers you need are already included.
 *
 * insert_front  prepend value, return the new head
 * delete_value  remove the first node whose value matches, return the new head
 *               (list unchanged if value is absent)
 * reverse_list  reverse in place, return the new head
 * free_list     free every node
 *
 * When the four functions are done:
 *   gcc -Wall -Wextra -g -o 01-list 01-list.c && ./01-list
 * Leaks:
 *   valgrind --leak-check=full ./01-list
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
	int value;
	struct node *next;
} node_t;

node_t *insert_front(node_t *head, int value)
{
	(void)value;
	return head;
}

node_t *delete_value(node_t *head, int value)
{
	(void)value;
	return head;
}

node_t *reverse_list(node_t *head)
{
	return head;
}

void free_list(node_t *head)
{
	(void)head;
}

static int g_failures;

static void expect_eq(const char *what, int got, int want)
{
	if (got != want) {
		fprintf(stderr, "FAIL %s: got %d, want %d\n", what, got, want);
		g_failures++;
	}
}

static void expect_list(const char *what, node_t *head, const int *want, int n)
{
	int i;

	for (i = 0; i < n; i++) {
		char label[64];

		if (head == NULL) {
			fprintf(stderr, "FAIL %s: list ended at index %d\n", what, i);
			g_failures++;
			return;
		}
		snprintf(label, sizeof(label), "%s[%d]", what, i);
		expect_eq(label, head->value, want[i]);
		head = head->next;
	}
	if (head != NULL) {
		fprintf(stderr, "FAIL %s: list longer than %d\n", what, n);
		g_failures++;
	}
}

static node_t *build(const int *values, int n)
{
	node_t *head = NULL;
	int i;

	for (i = n - 1; i >= 0; i--)
		head = insert_front(head, values[i]);
	return head;
}

int main(void)
{
	node_t *head;
	int seq[] = {1, 2, 3, 4};
	int rev[] = {4, 3, 2, 1};
	int deleted[] = {1, 2, 4};

	head = NULL;
	head = reverse_list(head);
	expect_list("reverse empty", head, NULL, 0);

	head = insert_front(NULL, 7);
	expect_list("single", head, (int[]){7}, 1);
	head = reverse_list(head);
	expect_list("reverse single", head, (int[]){7}, 1);
	head = delete_value(head, 7);
	expect_list("delete only node", head, NULL, 0);
	free_list(head);

	head = build(seq, 4);
	expect_list("built", head, seq, 4);
	head = reverse_list(head);
	expect_list("reversed", head, rev, 4);
	head = reverse_list(head);
	expect_list("reversed twice", head, seq, 4);

	head = delete_value(head, 3);
	expect_list("delete middle", head, deleted, 3);
	head = delete_value(head, 1);
	expect_list("delete head", head, (int[]){2, 4}, 2);
	head = delete_value(head, 4);
	expect_list("delete tail", head, (int[]){2}, 1);
	head = delete_value(head, 99);
	expect_list("delete missing", head, (int[]){2}, 1);
	free_list(head);

	head = NULL;
	head = delete_value(head, 1);
	expect_list("delete on empty", head, NULL, 0);
	free_list(head);

	if (g_failures == 0) {
		printf("ok\n");
		return 0;
	}
	fprintf(stderr, "%d failure(s)\n", g_failures);
	return 1;
}
