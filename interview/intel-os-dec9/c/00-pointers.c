/*
 * Drill 0. Pointers. Time box: 20 minutes.
 *
 * Implement the four functions. In sum_by_pointer, find_byte, and mem_copy,
 * walk with pointers. Do not use the [] operator or anything from <string.h>.
 *
 *   gcc -Wall -Wextra -g -o 00-pointers 00-pointers.c && ./00-pointers
 */
#include <stdio.h>
#include <stddef.h>

void swap_int(int *a, int *b)
{
	int temp = *a;
	*a = *b;
	*b = temp;
}

/* Sum n ints starting at p. n == 0 returns 0. */
int sum_by_pointer(const int *p, size_t n)
{
	int sum = 0;
	for (size_t i = 0; i < n; i++) {
		sum += *(p + i);
	}
	return sum;
}

/* Pointer to the first byte equal to byte, or NULL. */
void *find_byte(const void *buf, size_t n, unsigned char byte)
{
	const unsigned char *p = buf;
	for (size_t i = 0; i < n; i++) {
		if (p[i] == byte) {
			return (void*)(p + i);
		}
	}
	return NULL;
}

/*
 * Copy n bytes from src to dst. The ranges do not overlap.
 * Return dst. n == 0 leaves dst unchanged.
 */
void *mem_copy(void *dst, const void *src, size_t n)
{
	const unsigned char *p = src;
	unsigned char *q = dst;
	for (size_t i = 0; i < n; i++) {
		q[i] = p[i];
	}
	return dst;
}

static int g_failures;

static void expect_eq(const char *what, int got, int want)
{
	if (got != want) {
		fprintf(stderr, "FAIL %s: got %d, want %d\n", what, got, want);
		g_failures++;
	}
}

static void expect_ptr(const char *what, const void *got, const void *want)
{
	if (got != want) {
		fprintf(stderr, "FAIL %s: got %p, want %p\n", what, got, want);
		g_failures++;
	}
}

int main(void)
{
	int x = 3;
	int y = 9;
	int same = 4;
	int nums[] = {1, -2, 3, 4};
	unsigned char buf[] = {'h', 'e', 'l', 'l', 'o'};
	unsigned char dst[5] = {0, 0, 0, 0, 0};
	unsigned char src[5] = {9, 8, 7, 6, 5};

	swap_int(&x, &y);
	expect_eq("swap x", x, 9);
	expect_eq("swap y", y, 3);
	swap_int(&same, &same);
	expect_eq("swap same", same, 4);

	expect_eq("sum four", sum_by_pointer(nums, 4), 6);
	expect_eq("sum one", sum_by_pointer(nums, 1), 1);
	expect_eq("sum none", sum_by_pointer(nums, 0), 0);

	expect_ptr("find l", find_byte(buf, 5, 'l'), &buf[2]);
	expect_ptr("find o", find_byte(buf, 5, 'o'), &buf[4]);
	expect_ptr("find missing", find_byte(buf, 5, 'z'), NULL);
	expect_ptr("find empty", find_byte(buf, 0, 'h'), NULL);

	expect_ptr("copy returns dst", mem_copy(dst, src, 5), dst);
	expect_eq("dst[0]", dst[0], 9);
	expect_eq("dst[4]", dst[4], 5);
	dst[0] = 1;
	mem_copy(dst, src, 0);
	expect_eq("copy zero keeps dst[0]", dst[0], 1);

	if (g_failures == 0) {
		printf("ok\n");
		return 0;
	}
	fprintf(stderr, "%d failure(s)\n", g_failures);
	return 1;
}
