#!/usr/bin/env python3
"""Generate the daily DSA practice set (2 easy + 2 medium per day) into
interview/intel-os-dec9/c/hr/: one stub per problem plus tests/<id>/*.in/.out.

Reference solutions live only in this file; expected outputs are computed
from them. Run: python3 tools/make_hr_daily.py
"""
import heapq
import pathlib
import random
from bisect import bisect_left, bisect_right
from collections import Counter, deque

HR = pathlib.Path(__file__).resolve().parent.parent / "interview" / "intel-os-dec9" / "c" / "hr"
P = []


def problem(pid, slug, day, level, minutes, topic, title, statement, stub):
    def wrap(fn):
        P.append(dict(pid=pid, slug=slug, day=day, level=level, minutes=minutes, topic=topic,
                      title=title, statement=statement.strip("\n"), stub=stub.strip("\n"), gen=fn))
        return fn
    return wrap


def ints(xs):
    return " ".join(map(str, xs))


ARR_MAIN = """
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
"""

# --------------------------------------------------------------------------- Thu 10
@problem("p10e1", "set-bits", "Thu 10 Dec", "easy", 15, "bit manipulation", "Status register audit", """
A board has n 64-bit status registers. Return the total number of bits that
are set (1) across all of them.

Input
  n
  r[0] r[1] ... r[n-1]        (unsigned 64-bit)

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  0 <= r[i] <= 18446744073709551615

Sample
  3
  7 0 18446744073709551615    -> 3 + 0 + 64
  -> 67
""", """
long long totalSetBits(int n, unsigned long long *r)
{
	(void)n;
	(void)r;
	return 0;
}

int main(void)
{
	int n;

	if (scanf("%d", &n) != 1)
		return 1;
	unsigned long long *r = malloc(sizeof(*r) * (size_t)n);
	if (!r)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%llu", &r[i]) != 1)
			return 1;
	printf("%lld\\n", totalSetBits(n, r));
	free(r);
	return 0;
}
""")
def g(rng):
    def t(r):
        return f"{len(r)}\n{ints(r)}\n", str(sum(bin(x).count("1") for x in r))
    yield t([7, 0, 2**64 - 1])
    yield t([0])
    yield t([1 << 63, 1 << 32, 1 << 31])
    yield t([rng.getrandbits(64) for _ in range(1000)])
    yield t([2**64 - 1] * 200000)
    yield t([rng.getrandbits(64) for _ in range(200000)])


@problem("p10e2", "balanced", "Thu 10 Dec", "easy", 15, "stack", "Balanced config brackets", """
A config line contains only the characters ( ) [ ] { }. Return 1 if every
bracket is closed by the matching type in the right order, else 0.

Input
  s                            (one line, no spaces)

Output
  1 or 0

Constraints
  1 <= |s| <= 10^6

Sample
  ([]{()})  -> 1
  ([)]      -> 0

Hidden tests include very deep nesting.
""", """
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
	printf("%d\\n", isBalanced(s));
	free(s);
	return 0;
}
""")
def g(rng):
    def ref(s):
        st, m = [], {")": "(", "]": "[", "}": "{"}
        for ch in s:
            if ch in "([{":
                st.append(ch)
            elif not st or st.pop() != m[ch]:
                return "0"
        return "0" if st else "1"
    def t(s):
        return s + "\n", ref(s)
    def gen_ok(n):
        out, st = [], []
        while len(out) + len(st) < n:
            if st and rng.random() < 0.5:
                out.append({"(": ")", "[": "]", "{": "}"}[st.pop()])
            else:
                c = rng.choice("([{")
                st.append(c)
                out.append(c)
        while st:
            out.append({"(": ")", "[": "]", "{": "}"}[st.pop()])
        return "".join(out)
    yield t("([]{()})")
    yield t("([)]")
    yield t(")")
    yield t("((")
    yield t("(" * 500000 + ")" * 500000)
    ok = gen_ok(999990)
    yield t(ok)
    yield t(ok[:-1] + ("]" if ok[-1] != "]" else ")"))


@problem("p10m1", "pair-count", "Thu 10 Dec", "medium", 35, "sorting / two pointers / hashing", "Matching power budgets", """
Each of n devices has a power value a[i]. Count pairs (i, j) with i < j such
that a[i] + a[j] == k.

Input
  n k
  a[0] ... a[n-1]

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  -10^9 <= a[i] <= 10^9
  -2*10^9 <= k <= 2*10^9

Sample
  5 6
  1 5 3 3 7      -> (1,5) (3,3)
  -> 2

Hidden tests: all values equal, large magnitudes, n at the limit.
""", """
long long countPairs(int n, int *a, long long k)
{
	(void)n;
	(void)a;
	(void)k;
	return 0;
}

int main(void)
{
	int n;
	long long k;

	if (scanf("%d %lld", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	printf("%lld\\n", countPairs(n, a, k));
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a, k):
        c, tot = Counter(), 0
        for x in a:
            tot += c[k - x]
            c[x] += 1
        return f"{len(a)} {k}\n{ints(a)}\n", str(tot)
    yield t([1, 5, 3, 3, 7], 6)
    yield t([4], 8)
    yield t([10**9, 10**9, -10**9], 2 * 10**9)
    yield t([rng.randint(-50, 50) for _ in range(2000)], 7)
    yield t([5] * 200000, 10)
    yield t([rng.randint(-10**9, 10**9) for _ in range(200000)], 0)
    yield t([rng.choice([-10**9, 10**9, 0]) for _ in range(200000)], 0)


@problem("p10m2", "subarray-sum", "Thu 10 Dec", "medium", 40, "prefix sums + hash table", "Exact energy windows", """
Count the contiguous subarrays of a whose sum is exactly k.

Input
  n k
  a[0] ... a[n-1]

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  -10^4 <= a[i] <= 10^4
  -10^9 <= k <= 10^9

Sample
  5 3
  1 2 1 -1 3     -> [1 2] [2 1] [1 2 1 -1] [1 -1 3] [3]
  -> 5

You need your own hash table in C (or sort the prefix sums).
""", """
long long countSubarrays(int n, int *a, long long k)
{
	(void)n;
	(void)a;
	(void)k;
	return 0;
}

int main(void)
{
	int n;
	long long k;

	if (scanf("%d %lld", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	printf("%lld\\n", countSubarrays(n, a, k));
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a, k):
        c, s, tot = Counter({0: 1}), 0, 0
        for x in a:
            s += x
            tot += c[s - k]
            c[s] += 1
        return f"{len(a)} {k}\n{ints(a)}\n", str(tot)
    yield t([1, 2, 1, -1, 3], 3)
    yield t([5], 5)
    yield t([0] * 10, 0)
    yield t([rng.randint(-5, 5) for _ in range(3000)], 2)
    yield t([0] * 200000, 0)
    yield t([rng.randint(-10**4, 10**4) for _ in range(200000)], 0)
    yield t([10**4] * 200000, 10**9)


# --------------------------------------------------------------------------- Fri 11
@problem("p11e1", "rotate", "Fri 11 Dec", "easy", 15, "arrays / modulo", "Rotate the ring buffer", """
Rotate the array right by k positions in place (the last element moves to
the front, k times). Print the result.

Input
  n k
  a[0] ... a[n-1]

Output
  n integers on one line

Constraints
  1 <= n <= 2*10^5
  0 <= k <= 10^18
  |a[i]| <= 10^9

Sample
  5 2
  1 2 3 4 5
  -> 4 5 1 2 3
""", """
void rotateRight(int n, int *a, long long k)
{
	(void)n;
	(void)a;
	(void)k;
}

int main(void)
{
	int n;
	long long k;

	if (scanf("%d %lld", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	rotateRight(n, a, k);
	for (int i = 0; i < n; i++)
		printf("%d%c", a[i], i == n - 1 ? '\\n' : ' ');
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a, k):
        s = k % len(a)
        b = a[-s:] + a[:-s] if s else a[:]
        return f"{len(a)} {k}\n{ints(a)}\n", ints(b)
    yield t([1, 2, 3, 4, 5], 2)
    yield t([9], 10**18)
    yield t([1, 2, 3], 3)
    yield t([rng.randint(-10**9, 10**9) for _ in range(1000)], 999)
    yield t(list(range(100000)), 10**18)
    yield t([rng.randint(-10**9, 10**9) for _ in range(100000)], 123456789012345)


@problem("p11e2", "backspace", "Fri 11 Dec", "easy", 15, "stack", "Serial console backspaces", """
A serial console logs keystrokes. Lowercase letters are typed, '#' is a
backspace (it deletes the previous character; on an empty line it does
nothing). Return the final line as a new heap string (main frees it).
main prints EMPTY if the result is "".

Input
  s                            (lowercase letters and '#')

Output
  the final line, or EMPTY

Constraints
  1 <= |s| <= 10^6

Sample
  ab#c##d    -> d
  ##         -> EMPTY
""", """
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
""")
def g(rng):
    def t(s):
        st = []
        for ch in s:
            if ch == "#":
                if st:
                    st.pop()
            else:
                st.append(ch)
        return s + "\n", "".join(st) or "EMPTY"
    yield t("ab#c##d")
    yield t("##")
    yield t("a#")
    yield t("".join(rng.choice("ab#") for _ in range(5000)))
    yield t("x" * 500000 + "#" * 499999)
    yield t("".join(rng.choice("abcdefgh#") for _ in range(1000000)))


@problem("p11m1", "next-greater", "Fri 11 Dec", "medium", 35, "monotonic stack", "Next hotter sensor", """
For each reading a[i], find the first reading to its right that is strictly
greater. Write that value to out[i], or -1 if there is none.

Input
  n
  a[0] ... a[n-1]

Output
  n integers on one line

Constraints
  1 <= n <= 10^5
  |a[i]| <= 10^9

Sample
  6
  2 7 3 5 4 6
  -> 7 -1 5 6 6 -1

Hidden tests include a strictly decreasing array of maximum length.
""", ARR_MAIN.replace("int main", "void nextGreater(int n, int *a, int *out)\n{\n\t(void)n;\n\t(void)a;\n\t(void)out;\n}\n\nint main") + """	int *out = malloc(sizeof(*out) * (size_t)n);
	if (!out)
		return 1;
	nextGreater(n, a, out);
	for (int i = 0; i < n; i++)
		printf("%d%c", out[i], i == n - 1 ? '\\n' : ' ');
	free(out);
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a):
        res, st = [-1] * len(a), []
        for i, x in enumerate(a):
            while st and a[st[-1]] < x:
                res[st.pop()] = x
            st.append(i)
        return f"{len(a)}\n{ints(a)}\n", ints(res)
    yield t([2, 7, 3, 5, 4, 6])
    yield t([5])
    yield t([3, 3, 3])
    yield t([rng.randint(-100, 100) for _ in range(2000)])
    yield t(list(range(10**9, 10**9 - 100000, -1)))
    yield t([rng.randint(-10**9, 10**9) for _ in range(100000)])


@problem("p11m2", "window-max", "Fri 11 Dec", "medium", 40, "deque", "Peak load per window", """
For every window of k consecutive samples, report the maximum. There are
n-k+1 windows; write them to out[0..n-k].

Input
  n k
  a[0] ... a[n-1]

Output
  n-k+1 integers on one line

Constraints
  1 <= k <= n <= 10^5
  |a[i]| <= 10^9

Sample
  8 3
  1 3 -1 -3 5 3 6 7
  -> 3 3 5 5 6 7

Hidden tests: k = n/2 with n at the limit.
""", """
void windowMax(int n, int k, int *a, int *out)
{
	(void)n;
	(void)k;
	(void)a;
	(void)out;
}

int main(void)
{
	int n, k;

	if (scanf("%d %d", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	int *out = malloc(sizeof(*out) * (size_t)(n - k + 1));
	if (!a || !out)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	windowMax(n, k, a, out);
	for (int i = 0; i <= n - k; i++)
		printf("%d%c", out[i], i == n - k ? '\\n' : ' ');
	free(out);
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a, k):
        dq, res = deque(), []
        for i, x in enumerate(a):
            while dq and a[dq[-1]] <= x:
                dq.pop()
            dq.append(i)
            if dq[0] <= i - k:
                dq.popleft()
            if i >= k - 1:
                res.append(a[dq[0]])
        return f"{len(a)} {k}\n{ints(a)}\n", ints(res)
    yield t([1, 3, -1, -3, 5, 3, 6, 7], 3)
    yield t([4], 1)
    yield t([1, 2, 3], 3)
    yield t([rng.randint(-1000, 1000) for _ in range(3000)], 17)
    yield t(list(range(100000, 0, -1)), 50000)
    yield t([rng.randint(-10**9, 10**9) for _ in range(100000)], 50000)


# --------------------------------------------------------------------------- Sat 12
@problem("p12e1", "merge-sorted", "Sat 12 Dec", "easy", 15, "two pointers", "Merge two sorted logs", """
Two log files have timestamps sorted ascending. Merge them into one sorted
sequence in out[0..n+m-1].

Input
  n m
  a[0] ... a[n-1]
  b[0] ... b[m-1]

Output
  n+m integers on one line

Constraints
  1 <= n, m <= 10^5
  |a[i]|, |b[i]| <= 10^9, each array sorted ascending

Sample
  3 4
  1 4 9
  2 4 5 10
  -> 1 2 4 4 5 9 10
""", """
void mergeSorted(int n, int *a, int m, int *b, int *out)
{
	(void)n;
	(void)a;
	(void)m;
	(void)b;
	(void)out;
}

int main(void)
{
	int n, m;

	if (scanf("%d %d", &n, &m) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	int *b = malloc(sizeof(*b) * (size_t)m);
	int *out = malloc(sizeof(*out) * ((size_t)n + (size_t)m));
	if (!a || !b || !out)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	for (int i = 0; i < m; i++)
		if (scanf("%d", &b[i]) != 1)
			return 1;
	mergeSorted(n, a, m, b, out);
	for (int i = 0; i < n + m; i++)
		printf("%d%c", out[i], i == n + m - 1 ? '\\n' : ' ');
	free(out);
	free(b);
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a, b):
        a, b = sorted(a), sorted(b)
        return f"{len(a)} {len(b)}\n{ints(a)}\n{ints(b)}\n", ints(sorted(a + b))
    yield t([1, 4, 9], [2, 4, 5, 10])
    yield t([5], [5])
    yield t([1, 2, 3], [-3, -2])
    yield t([rng.randint(-100, 100) for _ in range(500)], [rng.randint(-100, 100) for _ in range(700)])
    yield t([rng.randint(-10**9, 10**9) for _ in range(100000)], [rng.randint(-10**9, 10**9) for _ in range(100000)])


LIST_MAIN = """
struct node {
	int val;
	struct node *next;
};

%FUNC%

int main(void)
{
	int n%EXTRA_DECL%;

	if (scanf("%d%EXTRA_FMT%", &n%EXTRA_ARG%) != %NARGS%)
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
	head = %CALL%;
	if (!head)
		puts("EMPTY");
	for (struct node *p = head; p; p = p->next)
		printf("%d%c", p->val, p->next ? ' ' : '\\n');
	while (head) {
		struct node *nx = head->next;
		free(head);
		head = nx;
	}
	return 0;
}
"""


@problem("p12e2", "list-dedupe", "Sat 12 Dec", "easy", 20, "linked list", "Dedupe a sorted IRQ list", """
main builds a singly linked list from n sorted values. Remove duplicate
values so each appears once, free every removed node, and return the head.

Input
  n
  v[0] ... v[n-1]              (sorted ascending)

Output
  the remaining values on one line

Constraints
  1 <= n <= 2*10^5
  |v[i]| <= 10^9

Sample
  6
  1 1 2 3 3 3
  -> 1 2 3

Run with ASAN=1 too: a removed node you forget to free is a leak.
""", LIST_MAIN.replace("%FUNC%", """struct node *dedupe(struct node *head)
{
	return head;
}""").replace("%EXTRA_DECL%", "").replace("%EXTRA_FMT%", "").replace("%EXTRA_ARG%", "").replace("%NARGS%", "1").replace("%CALL%", "dedupe(head)"))
def g(rng):
    def t(v):
        v = sorted(v)
        out = [x for i, x in enumerate(v) if i == 0 or v[i - 1] != x]
        return f"{len(v)}\n{ints(v)}\n", ints(out)
    yield t([1, 1, 2, 3, 3, 3])
    yield t([7])
    yield t([4] * 10)
    yield t([rng.randint(-20, 20) for _ in range(2000)])
    yield t([rng.randint(-10**9, 10**9) for _ in range(200000)])
    yield t([1] * 200000)


@problem("p12m1", "reverse-k", "Sat 12 Dec", "medium", 35, "linked list pointers", "Reverse packets in groups", """
Reverse the list in groups of k nodes. A final group shorter than k stays in
its original order. Relink the existing nodes; do not allocate new ones.

Input
  n k
  v[0] ... v[n-1]

Output
  the values after regrouping, on one line

Constraints
  1 <= n <= 2*10^5
  1 <= k <= n
  |v[i]| <= 10^9

Sample
  7 3
  1 2 3 4 5 6 7
  -> 3 2 1 6 5 4 7
""", LIST_MAIN.replace("%FUNC%", """struct node *reverseK(struct node *head, int k)
{
	(void)k;
	return head;
}""").replace("%EXTRA_DECL%", ", k").replace("%EXTRA_FMT%", " %d").replace("%EXTRA_ARG%", ", &k").replace("%NARGS%", "2").replace("%CALL%", "reverseK(head, k)"))
def g(rng):
    def t(v, k):
        out = []
        for i in range(0, len(v), k):
            grp = v[i:i + k]
            out += grp[::-1] if len(grp) == k else grp
        return f"{len(v)} {k}\n{ints(v)}\n", ints(out)
    yield t([1, 2, 3, 4, 5, 6, 7], 3)
    yield t([1], 1)
    yield t([1, 2, 3, 4], 4)
    yield t([1, 2, 3, 4, 5], 1)
    yield t([rng.randint(-10**9, 10**9) for _ in range(999)], 10)
    yield t(list(range(200000)), 200000)
    yield t([rng.randint(-10**9, 10**9) for _ in range(200000)], 7)


@problem("p12m2", "min-rooms", "Sat 12 Dec", "medium", 35, "sorting / sweep", "Minimum test benches", """
Each test job i occupies a bench for [s[i], e[i]) (it ends at e[i], so a job
starting at e[i] can reuse that bench). Return the minimum number of benches
so no two overlapping jobs share one.

Input
  n
  s[0] e[0]
  ...

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  0 <= s[i] < e[i] <= 10^9

Sample
  4
  0 30
  5 10
  10 20
  15 25
  -> 3
""", """
int minRooms(int n, int *s, int *e)
{
	(void)n;
	(void)s;
	(void)e;
	return 0;
}

int main(void)
{
	int n;

	if (scanf("%d", &n) != 1)
		return 1;
	int *s = malloc(sizeof(*s) * (size_t)n);
	int *e = malloc(sizeof(*e) * (size_t)n);
	if (!s || !e)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d %d", &s[i], &e[i]) != 2)
			return 1;
	printf("%d\\n", minRooms(n, s, e));
	free(e);
	free(s);
	return 0;
}
""")
def g(rng):
    def t(iv):
        ev = sorted([(s, 1) for s, _ in iv] + [(e, -1) for _, e in iv], key=lambda x: (x[0], x[1]))
        cur = best = 0
        for _, d in ev:
            cur += d
            best = max(best, cur)
        return f"{len(iv)}\n" + "".join(f"{s} {e}\n" for s, e in iv), str(best)
    def rnd(n, hi, span):
        out = []
        for _ in range(n):
            s = rng.randint(0, hi - 1)
            out.append((s, min(hi, s + rng.randint(1, span))))
        return out
    yield t([(0, 30), (5, 10), (10, 20), (15, 25)])
    yield t([(1, 2)])
    yield t([(1, 5), (5, 9), (9, 12)])
    yield t([(0, 10**9)] * 1000)
    yield t(rnd(2000, 10000, 500))
    yield t(rnd(200000, 10**9, 10**6))
    yield t([(i, i + 1) for i in range(200000)])


# --------------------------------------------------------------------------- Sun 13
@problem("p13e1", "count-of", "Sun 13 Dec", "easy", 20, "binary search (bounds)", "How many at this frequency", """
a is sorted ascending. Answer q queries: how many times does x appear in a?
countOf is called once per query.

Input
  n q
  a[0] ... a[n-1]
  x[0] ... x[q-1]

Output
  q integers, one per line

Constraints
  1 <= n, q <= 2*10^5
  |a[i]|, |x| <= 10^9

Sample
  6 3
  1 2 2 2 5 9
  2 3 9
  -> 3
     0
     1
""", """
int countOf(int n, int *a, int x)
{
	(void)n;
	(void)a;
	(void)x;
	return 0;
}

int main(void)
{
	int n, q;

	if (scanf("%d %d", &n, &q) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	if (!a)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	while (q--) {
		int x;
		if (scanf("%d", &x) != 1)
			return 1;
		printf("%d\\n", countOf(n, a, x));
	}
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a, qs):
        a = sorted(a)
        out = "\n".join(str(bisect_right(a, x) - bisect_left(a, x)) for x in qs)
        return f"{len(a)} {len(qs)}\n{ints(a)}\n{ints(qs)}\n", out
    yield t([1, 2, 2, 2, 5, 9], [2, 3, 9])
    yield t([5], [5, -5])
    yield t([-10**9, 10**9], [-10**9, 10**9, 0])
    a = [rng.randint(-50, 50) for _ in range(1000)]
    yield t(a, [rng.randint(-60, 60) for _ in range(1000)])
    a = [rng.randint(-1000, 1000) for _ in range(200000)]
    yield t(a, [rng.randint(-1100, 1100) for _ in range(200000)])
    yield t([7] * 200000, [7] * 200000)


@problem("p13e2", "isqrt", "Sun 13 Dec", "easy", 20, "binary search / overflow", "Integer square root", """
For each query x, print floor(sqrt(x)) exactly.

Input
  q
  x[0] ... x[q-1]              (unsigned 64-bit)

Output
  q integers, one per line

Constraints
  1 <= q <= 10^5
  0 <= x <= 10^18

Sample
  4
  0 15 16 1000000000000000000
  -> 0
     3
     4
     1000000000

Hidden tests: perfect squares minus one near 10^18 (sqrt() in double is not exact).
""", """
unsigned long long isqrt(unsigned long long x)
{
	(void)x;
	return 0;
}

int main(void)
{
	int q;

	if (scanf("%d", &q) != 1)
		return 1;
	while (q--) {
		unsigned long long x;
		if (scanf("%llu", &x) != 1)
			return 1;
		printf("%llu\\n", isqrt(x));
	}
	return 0;
}
""")
def g(rng):
    from math import isqrt
    def t(xs):
        return f"{len(xs)}\n{ints(xs)}\n", "\n".join(str(isqrt(x)) for x in xs)
    yield t([0, 15, 16, 10**18])
    yield t([1, 2, 3, 4])
    yield t([999999999999999999, (10**9 - 1) ** 2, (10**9 - 1) ** 2 - 1, (10**9) ** 2 - 1])
    xs = []
    for _ in range(50000):
        r = rng.randint(1, 10**9)
        xs += [r * r - 1, r * r]
    yield t(xs)
    yield t([rng.randint(0, 10**18) for _ in range(100000)])


@problem("p13m1", "top-k", "Sun 13 Dec", "medium", 40, "hashing / sorting / heap", "Top-k noisy interrupts", """
a holds IRQ numbers, one per interrupt. Print the k most frequent IRQ
numbers, most frequent first; break ties by the smaller IRQ number first.

Input
  n k
  a[0] ... a[n-1]

Output
  k integers on one line

Constraints
  1 <= n <= 2*10^5
  1 <= k <= number of distinct values
  0 <= a[i] <= 10^9

Sample
  8 2
  5 3 5 1 3 5 9 3
  -> 3 5            (both appear 3 times; 3 < 5)

Hidden tests: almost all values distinct.
""", """
void topK(int n, int *a, int k, int *out)
{
	(void)n;
	(void)a;
	(void)k;
	(void)out;
}

int main(void)
{
	int n, k;

	if (scanf("%d %d", &n, &k) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)n);
	int *out = malloc(sizeof(*out) * (size_t)k);
	if (!a || !out)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &a[i]) != 1)
			return 1;
	topK(n, a, k, out);
	for (int i = 0; i < k; i++)
		printf("%d%c", out[i], i == k - 1 ? '\\n' : ' ');
	free(out);
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a, k):
        c = Counter(a)
        best = sorted(c.items(), key=lambda kv: (-kv[1], kv[0]))[:k]
        return f"{len(a)} {k}\n{ints(a)}\n", ints(v for v, _ in best)
    yield t([5, 3, 5, 1, 3, 5, 9, 3], 2)
    yield t([7], 1)
    yield t([1, 2, 3, 4], 4)
    yield t([rng.randint(0, 30) for _ in range(3000)], 10)
    yield t([rng.randint(0, 10**9) for _ in range(200000)], 1000)
    a = [rng.randint(0, 50000) for _ in range(200000)]
    yield t(a, 20000)


@problem("p13m2", "ship-capacity", "Sun 13 Dec", "medium", 40, "binary search on the answer", "Firmware batches in d days", """
Firmware images must be flashed in the given order; w[i] is the size of
image i. Each day the programmer flashes a prefix of the remaining images
whose total size is at most its capacity C. Return the minimum C that
finishes all n images within d days.

Input
  n d
  w[0] ... w[n-1]

Output
  one integer

Constraints
  1 <= d <= n <= 2*10^5
  1 <= w[i] <= 10^9

Sample
  10 5
  1 2 3 4 5 6 7 8 9 10
  -> 15             (1..5 | 6 7 | 8 | 9 | 10)
""", """
long long shipCapacity(int n, int *w, int d)
{
	(void)n;
	(void)w;
	(void)d;
	return 0;
}

int main(void)
{
	int n, d;

	if (scanf("%d %d", &n, &d) != 2)
		return 1;
	int *w = malloc(sizeof(*w) * (size_t)n);
	if (!w)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &w[i]) != 1)
			return 1;
	printf("%lld\\n", shipCapacity(n, w, d));
	free(w);
	return 0;
}
""")
def g(rng):
    def t(w, d):
        def days(c):
            k, cur = 1, 0
            for x in w:
                if cur + x > c:
                    k, cur = k + 1, 0
                cur += x
            return k
        lo, hi = max(w), sum(w)
        while lo < hi:
            mid = (lo + hi) // 2
            if days(mid) <= d:
                hi = mid
            else:
                lo = mid + 1
        return f"{len(w)} {d}\n{ints(w)}\n", str(lo)
    yield t(list(range(1, 11)), 5)
    yield t([7], 1)
    yield t([3, 2, 2, 4, 1, 4], 3)
    yield t([rng.randint(1, 100) for _ in range(2000)], 37)
    yield t([10**9] * 200000, 1)
    yield t([rng.randint(1, 10**9) for _ in range(200000)], 1000)


# --------------------------------------------------------------------------- Mon 14
@problem("p14e1", "find-judge", "Mon 14 Dec", "easy", 15, "graph degrees", "Find the root of trust", """
n nodes are labelled 1..n. Each of the m pairs (a, b) means "a trusts b".
The root of trust is trusted by every other node and trusts nobody. Return
its label, or -1 if there is none.

Input
  n m
  a[0] b[0]
  ...

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  0 <= m <= 2*10^5, no self-trust, no repeated pairs

Sample
  3 2
  1 3
  2 3
  -> 3
""", """
int findJudge(int n, int m, int *a, int *b)
{
	(void)n;
	(void)m;
	(void)a;
	(void)b;
	return -1;
}

int main(void)
{
	int n, m;

	if (scanf("%d %d", &n, &m) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)(m + 1));
	int *b = malloc(sizeof(*b) * (size_t)(m + 1));
	if (!a || !b)
		return 1;
	for (int i = 0; i < m; i++)
		if (scanf("%d %d", &a[i], &b[i]) != 2)
			return 1;
	printf("%d\\n", findJudge(n, m, a, b));
	free(b);
	free(a);
	return 0;
}
""")
def g(rng):
    def t(n, pairs):
        ind, out = [0] * (n + 1), [0] * (n + 1)
        for a, b in pairs:
            out[a] += 1
            ind[b] += 1
        ans = next((i for i in range(1, n + 1) if ind[i] == n - 1 and out[i] == 0), -1)
        return f"{n} {len(pairs)}\n" + "".join(f"{a} {b}\n" for a, b in pairs), str(ans)
    yield t(3, [(1, 3), (2, 3)])
    yield t(1, [])
    yield t(3, [(1, 3), (2, 3), (3, 1)])
    yield t(2, [])
    n = 200000
    j = 123457
    yield t(n, [(i, j) for i in range(1, n + 1) if i != j])
    p = [(i, j) for i in range(1, n + 1) if i != j]
    p[-1] = (j, 1)
    yield t(n, p)


@problem("p14e2", "spiral", "Mon 14 Dec", "easy", 25, "matrix traversal", "Spiral memory dump", """
Print the r x c matrix in clockwise spiral order, starting at the top-left
corner. Write the values to out[0..r*c-1].

Input
  r c
  r lines of c integers

Output
  r*c integers on one line

Constraints
  1 <= r, c <= 1000
  |g[i][j]| <= 10^9

Sample
  3 4
  1 2 3 4
  5 6 7 8
  9 10 11 12
  -> 1 2 3 4 8 12 11 10 9 5 6 7
""", """
void spiral(int r, int c, int **g, int *out)
{
	(void)r;
	(void)c;
	(void)g;
	(void)out;
}

int main(void)
{
	int r, c;

	if (scanf("%d %d", &r, &c) != 2)
		return 1;
	int **g = malloc(sizeof(*g) * (size_t)r);
	int *out = malloc(sizeof(*out) * (size_t)r * (size_t)c);
	if (!g || !out)
		return 1;
	for (int i = 0; i < r; i++) {
		g[i] = malloc(sizeof(*g[i]) * (size_t)c);
		if (!g[i])
			return 1;
		for (int j = 0; j < c; j++)
			if (scanf("%d", &g[i][j]) != 1)
				return 1;
	}
	spiral(r, c, g, out);
	for (long i = 0; i < (long)r * c; i++)
		printf("%d%c", out[i], i == (long)r * c - 1 ? '\\n' : ' ');
	for (int i = 0; i < r; i++)
		free(g[i]);
	free(g);
	free(out);
	return 0;
}
""")
def g(rng):
    def t(m):
        r, c = len(m), len(m[0])
        out, top, bot, lef, rig = [], 0, r - 1, 0, c - 1
        while top <= bot and lef <= rig:
            out += [m[top][j] for j in range(lef, rig + 1)]
            out += [m[i][rig] for i in range(top + 1, bot + 1)]
            if top < bot:
                out += [m[bot][j] for j in range(rig - 1, lef - 1, -1)]
            if lef < rig:
                out += [m[i][lef] for i in range(bot - 1, top, -1)]
            top, bot, lef, rig = top + 1, bot - 1, lef + 1, rig - 1
        return f"{r} {c}\n" + "".join(ints(row) + "\n" for row in m), ints(out)
    yield t([[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12]])
    yield t([[5]])
    yield t([[1, 2, 3]])
    yield t([[1], [2], [3]])
    yield t([[rng.randint(-9, 9) for _ in range(7)] for _ in range(6)])
    yield t([[rng.randint(-10**9, 10**9) for _ in range(1000)] for _ in range(1000)])


@problem("p14m1", "build-order", "Mon 14 Dec", "medium", 40, "topological sort + heap", "Module load order", """
n kernel modules are numbered 1..n. Each of the m pairs (a, b) means module
a must load before module b. Write a valid load order to out[] and return n;
if several orders are valid, use the lexicographically smallest one. If the
dependencies have a cycle, return -1 (main prints CYCLE).

Input
  n m
  a[0] b[0]
  ...

Output
  n integers on one line, or CYCLE

Constraints
  1 <= n <= 10^5
  0 <= m <= 2*10^5

Sample
  5 4
  1 3
  2 3
  3 5
  4 5
  -> 1 2 3 4 5

Needs adjacency lists and a min-heap you write yourself.
""", """
int buildOrder(int n, int m, int *a, int *b, int *out)
{
	(void)n;
	(void)m;
	(void)a;
	(void)b;
	(void)out;
	return -1;
}

int main(void)
{
	int n, m;

	if (scanf("%d %d", &n, &m) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)(m + 1));
	int *b = malloc(sizeof(*b) * (size_t)(m + 1));
	int *out = malloc(sizeof(*out) * (size_t)n);
	if (!a || !b || !out)
		return 1;
	for (int i = 0; i < m; i++)
		if (scanf("%d %d", &a[i], &b[i]) != 2)
			return 1;
	int k = buildOrder(n, m, a, b, out);
	if (k < 0)
		puts("CYCLE");
	for (int i = 0; i < k; i++)
		printf("%d%c", out[i], i == k - 1 ? '\\n' : ' ');
	free(out);
	free(b);
	free(a);
	return 0;
}
""")
def g(rng):
    def t(n, edges):
        adj, ind = [[] for _ in range(n + 1)], [0] * (n + 1)
        for a, b in edges:
            adj[a].append(b)
            ind[b] += 1
        h = [i for i in range(1, n + 1) if ind[i] == 0]
        heapq.heapify(h)
        out = []
        while h:
            u = heapq.heappop(h)
            out.append(u)
            for v in adj[u]:
                ind[v] -= 1
                if ind[v] == 0:
                    heapq.heappush(h, v)
        ans = ints(out) if len(out) == n else "CYCLE"
        return f"{n} {len(edges)}\n" + "".join(f"{a} {b}\n" for a, b in edges), ans
    def dag(n, m):
        perm = list(range(1, n + 1))
        rng.shuffle(perm)
        seen, edges = set(), []
        while len(edges) < m:
            i, j = sorted(rng.sample(range(n), 2))
            if (i, j) not in seen:
                seen.add((i, j))
                edges.append((perm[i], perm[j]))
        return edges
    yield t(5, [(1, 3), (2, 3), (3, 5), (4, 5)])
    yield t(1, [])
    yield t(3, [(1, 2), (2, 3), (3, 1)])
    yield t(4, [(4, 1), (3, 1)])
    yield t(200, dag(200, 600))
    yield t(100000, dag(100000, 200000))
    e = dag(100000, 199999)
    e.append((e[0][1], e[0][0]))
    yield t(100000, e)


@problem("p14m2", "grid-steps", "Mon 14 Dec", "medium", 40, "BFS on a grid", "Shortest route on the board", """
A PCB grid has free cells '.', blocked cells '#', one start 'S' and one end
'E'. Moving up/down/left/right to a non-blocked cell costs 1 step. Return the
minimum number of steps from S to E, or -1 if E is unreachable.

Input
  r c
  r lines of c characters

Output
  one integer

Constraints
  1 <= r, c <= 1000

Sample
  3 4
  S.#.
  ..#E
  ....
  -> 6

Hidden tests: 1000 x 1000 with a long snake path (recursive DFS will crash).
""", """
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
	printf("%d\\n", minSteps(r, c, g));
	for (int i = 0; i < r; i++)
		free(g[i]);
	free(g);
	return 0;
}
""")
def g(rng):
    def t(rows):
        r, c = len(rows), len(rows[0])
        s = next((i, j) for i in range(r) for j in range(c) if rows[i][j] == "S")
        dist = {s: 0}
        q = deque([s])
        ans = -1
        while q:
            i, j = q.popleft()
            if rows[i][j] == "E":
                ans = dist[(i, j)]
                break
            for di, dj in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                ni, nj = i + di, j + dj
                if 0 <= ni < r and 0 <= nj < c and rows[ni][nj] != "#" and (ni, nj) not in dist:
                    dist[(ni, nj)] = dist[(i, j)] + 1
                    q.append((ni, nj))
        return f"{r} {c}\n" + "".join(x + "\n" for x in rows), str(ans)
    yield t(["S.#.", "..#E", "...."])
    yield t(["SE"])
    yield t(["S#E"])
    g1 = [[("#" if rng.random() < 0.3 else ".") for _ in range(60)] for _ in range(50)]
    g1[0][0], g1[49][59] = "S", "E"
    yield t(["".join(x) for x in g1])
    n = 1000
    snake = [["."] * n for _ in range(n)]
    for i in range(1, n, 2):
        for j in range(n):
            snake[i][j] = "#"
        snake[i][n - 1 if (i // 2) % 2 == 0 else 0] = "."
    snake[0][0] = "S"
    snake[n - 1][n - 1] = "E"
    yield t(["".join(x) for x in snake])
    big = [["."] * n for _ in range(n)]
    big[0][0], big[n - 1][n - 1] = "S", "E"
    yield t(["".join(x) for x in big])


# --------------------------------------------------------------------------- Tue 15
@problem("p15e1", "climb", "Tue 15 Dec", "easy", 15, "1-D DP", "Ways up the boot stages", """
A boot sequence has n stages. Each step advances 1 or 2 stages. Count the
distinct ways to reach stage n from stage 0, modulo 1000000007.

Input
  n

Output
  one integer

Constraints
  1 <= n <= 10^7

Sample
  4   -> 5      (1111 112 121 211 22)

Hidden tests: n = 10^7 (plain recursion never finishes).
""", """
int climbWays(long long n)
{
	(void)n;
	return 0;
}

int main(void)
{
	long long n;

	if (scanf("%lld", &n) != 1)
		return 1;
	printf("%d\\n", climbWays(n));
	return 0;
}
""")
def g(rng):
    def t(n):
        a, b = 1, 1
        for _ in range(n - 1):
            a, b = b, (a + b) % 1000000007
        return f"{n}\n", str(b)
    yield t(4)
    yield t(1)
    yield t(2)
    yield t(90)
    yield t(10**7)


@problem("p15e2", "max-subarray", "Tue 15 Dec", "easy", 15, "Kadane", "Best stretch of power savings", """
Return the largest sum of a non-empty contiguous subarray.

Input
  n
  a[0] ... a[n-1]

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  |a[i]| <= 10^9

Sample
  9
  -2 1 -3 4 -1 2 1 -5 4
  -> 6

Hidden tests: all negative; all 10^9.
""", ARR_MAIN.replace("int main", "long long maxSubarray(int n, int *a)\n{\n\t(void)n;\n\t(void)a;\n\treturn 0;\n}\n\nint main") + """	printf("%lld\\n", maxSubarray(n, a));
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a):
        best, cur = a[0], 0
        for x in a:
            cur = max(x, cur + x)
            best = max(best, cur)
        return f"{len(a)}\n{ints(a)}\n", str(best)
    yield t([-2, 1, -3, 4, -1, 2, 1, -5, 4])
    yield t([-7])
    yield t([-3, -1, -2])
    yield t([rng.randint(-100, 100) for _ in range(3000)])
    yield t([10**9] * 200000)
    yield t([rng.randint(-10**9, 10**9) for _ in range(200000)])


@problem("p15m1", "coin-change", "Tue 15 Dec", "medium", 35, "unbounded DP", "Fewest power credits", """
Credit denominations c[0..n-1] are available in unlimited quantity. Return
the fewest credits that sum exactly to amount, or -1 if impossible.

Input
  n amount
  c[0] ... c[n-1]

Output
  one integer

Constraints
  1 <= n <= 50
  0 <= amount <= 5*10^4
  1 <= c[i] <= 5*10^4

Sample
  3 11
  1 2 5
  -> 3           (5 + 5 + 1)

Hidden tests: greedy (largest coin first) gives the wrong answer.
""", """
int minCoins(int n, int *c, int amount)
{
	(void)n;
	(void)c;
	(void)amount;
	return -1;
}

int main(void)
{
	int n, amount;

	if (scanf("%d %d", &n, &amount) != 2)
		return 1;
	int *c = malloc(sizeof(*c) * (size_t)n);
	if (!c)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d", &c[i]) != 1)
			return 1;
	printf("%d\\n", minCoins(n, c, amount));
	free(c);
	return 0;
}
""")
def g(rng):
    def t(c, amt):
        INF = 10**9
        dp = [0] + [INF] * amt
        for x in range(1, amt + 1):
            b = INF
            for v in c:
                if v <= x and dp[x - v] + 1 < b:
                    b = dp[x - v] + 1
            dp[x] = b
        return f"{len(c)} {amt}\n{ints(c)}\n", str(dp[amt] if dp[amt] < INF else -1)
    yield t([1, 2, 5], 11)
    yield t([2], 3)
    yield t([7], 0)
    yield t([1, 3, 4], 6)
    yield t([9, 6, 5, 1], 11)
    yield t(rng.sample(range(2, 5000), 50), 49999)
    yield t([49999, 49998] + rng.sample(range(10000, 20000), 48), 50000)


@problem("p15m2", "lcs", "Tue 15 Dec", "medium", 40, "2-D DP", "Longest common trace", """
Return the length of the longest common subsequence of two strings.

Input
  a
  b

Output
  one integer

Constraints
  1 <= |a|, |b| <= 3000, lowercase letters

Sample
  abcde
  ace
  -> 3

Hidden tests: both strings of length 3000. A 3000 x 3000 int table on the
stack is about 36 MB; think about where it lives.
""", """
int lcs(const char *a, const char *b)
{
	(void)a;
	(void)b;
	return 0;
}

int main(void)
{
	static char a[3002], b[3002];

	if (scanf("%3000s %3000s", a, b) != 2)
		return 1;
	printf("%d\\n", lcs(a, b));
	return 0;
}
""")
def g(rng):
    def t(a, b):
        prev = [0] * (len(b) + 1)
        for ca in a:
            cur = [0] * (len(b) + 1)
            for j, cb in enumerate(b, 1):
                cur[j] = prev[j - 1] + 1 if ca == cb else (prev[j] if prev[j] > cur[j - 1] else cur[j - 1])
            prev = cur
        return f"{a}\n{b}\n", str(prev[-1])
    def rs(n, al="abcd"):
        return "".join(rng.choice(al) for _ in range(n))
    yield t("abcde", "ace")
    yield t("a", "b")
    yield t("abc", "abc")
    yield t(rs(200), rs(300))
    yield t(rs(3000), rs(3000))
    yield t(rs(3000, "ab"), rs(2999, "abc"))


# --------------------------------------------------------------------------- Wed 16
@problem("p16e1", "tree-height", "Wed 16 Dec", "easy", 25, "trees (parent array)", "Depth of the device tree", """
A device tree has n nodes 0..n-1; parent[i] is the parent of node i, and the
root has parent -1. Return the height: the number of edges on the longest
path from the root down to a leaf.

Input
  n
  parent[0] ... parent[n-1]

Output
  one integer

Constraints
  1 <= n <= 2*10^5, exactly one root, the input is a valid tree

Sample
  5
  -1 0 0 1 3
  -> 3            (0 -> 1 -> 3 -> 4)

Hidden tests: a single chain of 2*10^5 nodes.
""", ARR_MAIN.replace("int main", "int treeHeight(int n, int *parent)\n{\n\t(void)n;\n\t(void)parent;\n\treturn 0;\n}\n\nint main") + """	printf("%d\\n", treeHeight(n, a));
	free(a);
	return 0;
}
""")
def g(rng):
    def t(par):
        n = len(par)
        ch = [[] for _ in range(n)]
        root = par.index(-1)
        for i, p in enumerate(par):
            if p >= 0:
                ch[p].append(i)
        best, q = 0, deque([(root, 0)])
        while q:
            u, d = q.popleft()
            best = max(best, d)
            for v in ch[u]:
                q.append((v, d + 1))
        return f"{n}\n{ints(par)}\n", str(best)
    def rnd_tree(n):
        order = list(range(n))
        rng.shuffle(order)
        par = [0] * n
        par[order[0]] = -1
        for k in range(1, n):
            par[order[k]] = order[rng.randrange(k)]
        return par
    yield t([-1, 0, 0, 1, 3])
    yield t([-1])
    yield t(rnd_tree(1000))
    n = 200000
    order = list(range(n))
    rng.shuffle(order)
    chain = [0] * n
    chain[order[0]] = -1
    for k in range(1, n):
        chain[order[k]] = order[k - 1]
    yield t(chain)
    yield t([-1] + [0] * (n - 1))
    yield t(rnd_tree(n))


@problem("p16e2", "reverse-bits", "Wed 16 Dec", "easy", 15, "bit manipulation", "Reverse a register's bits", """
For each 32-bit unsigned value, print the value whose bit 31 is the input's
bit 0, bit 30 is the input's bit 1, and so on.

Input
  q
  x[0] ... x[q-1]

Output
  q integers, one per line

Constraints
  1 <= q <= 2*10^5
  0 <= x <= 4294967295

Sample
  3
  1 2147483648 43261596
  -> 2147483648
     1
     964176192
""", """
uint32_t reverseBits(uint32_t x)
{
	(void)x;
	return 0;
}

int main(void)
{
	int q;

	if (scanf("%d", &q) != 1)
		return 1;
	while (q--) {
		uint32_t x;
		if (scanf("%" SCNu32, &x) != 1)
			return 1;
		printf("%" PRIu32 "\\n", reverseBits(x));
	}
	return 0;
}
""")
def g(rng):
    def t(xs):
        return f"{len(xs)}\n{ints(xs)}\n", "\n".join(str(int(f"{x:032b}"[::-1], 2)) for x in xs)
    yield t([1, 2147483648, 43261596])
    yield t([0, 4294967295])
    yield t([rng.getrandbits(32) for _ in range(1000)])
    yield t([rng.getrandbits(32) for _ in range(200000)])


@problem("p16m1", "union-find", "Wed 16 Dec", "medium", 35, "union-find (DSU)", "Merging power domains", """
n power domains start separate. Each of q operations merges the domains
containing a and b (they may already be merged). After each operation, write
the current number of separate groups to out[i].

Input
  n q
  a[0] b[0]
  ...                          (1-based labels)

Output
  q integers, one per line

Constraints
  1 <= n, q <= 2*10^5

Sample
  5 4
  1 2
  3 4
  2 1
  1 4
  -> 4
     3
     3
     2

Hidden tests: a long chain of merges (no path compression -> TLE).
""", """
void groupsAfter(int n, int q, int *a, int *b, int *out)
{
	(void)n;
	(void)q;
	(void)a;
	(void)b;
	(void)out;
}

int main(void)
{
	int n, q;

	if (scanf("%d %d", &n, &q) != 2)
		return 1;
	int *a = malloc(sizeof(*a) * (size_t)q);
	int *b = malloc(sizeof(*b) * (size_t)q);
	int *out = malloc(sizeof(*out) * (size_t)q);
	if (!a || !b || !out)
		return 1;
	for (int i = 0; i < q; i++)
		if (scanf("%d %d", &a[i], &b[i]) != 2)
			return 1;
	groupsAfter(n, q, a, b, out);
	for (int i = 0; i < q; i++)
		printf("%d\\n", out[i]);
	free(out);
	free(b);
	free(a);
	return 0;
}
""")
def g(rng):
    def t(n, ops):
        par = list(range(n + 1))
        def f(x):
            while par[x] != x:
                par[x] = par[par[x]]
                x = par[x]
            return x
        k, res = n, []
        for a, b in ops:
            ra, rb = f(a), f(b)
            if ra != rb:
                par[ra] = rb
                k -= 1
            res.append(k)
        return f"{n} {len(ops)}\n" + "".join(f"{a} {b}\n" for a, b in ops), "\n".join(map(str, res))
    yield t(5, [(1, 2), (3, 4), (2, 1), (1, 4)])
    yield t(1, [(1, 1)])
    yield t(100, [(rng.randint(1, 100), rng.randint(1, 100)) for _ in range(300)])
    n = 200000
    yield t(n, [(i, i + 1) for i in range(1, n)] + [(1, n)])
    yield t(n, [(rng.randint(1, n), rng.randint(1, n)) for _ in range(200000)])


@problem("p16m2", "trie", "Wed 16 Dec", "medium", 45, "trie", "Prefix lookup for sysfs paths", """
Insert n lowercase words, then answer q queries: how many inserted words
start with the given prefix? (Duplicates count separately.) Implement
addWord and countPrefix with whatever structure you like; main calls
addWord n times, then countPrefix q times.

Input
  n q
  n words
  q prefixes

Output
  q integers, one per line

Constraints
  1 <= n, q <= 10^5
  1 <= length <= 20, lowercase letters
  total characters <= 2*10^6

Sample
  4 3
  cpu cpufreq cpuidle power
  cpu cpuf x
  -> 3
     1
     0

Hidden tests: n = q = 10^5 (comparing every query with every word -> TLE).
""", """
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
		printf("%d\\n", countPrefix(buf));
	}
	return 0;
}
""")
def g(rng):
    def t(words, qs):
        c = Counter()
        for w in words:
            for i in range(1, len(w) + 1):
                c[w[:i]] += 1
        return f"{len(words)} {len(qs)}\n{' '.join(words)}\n{' '.join(qs)}\n", "\n".join(str(c[p]) for p in qs)
    def rw(lo, hi, al="abc"):
        return "".join(rng.choice(al) for _ in range(rng.randint(lo, hi)))
    yield t(["cpu", "cpufreq", "cpuidle", "power"], ["cpu", "cpuf", "x"])
    yield t(["a"], ["a", "aa"])
    yield t([rw(1, 6) for _ in range(500)], [rw(1, 4) for _ in range(500)])
    yield t([rw(10, 20) for _ in range(100000)], [rw(1, 8) for _ in range(100000)])
    yield t(["a" * 20] * 100000, ["a" * rng.randint(1, 20) for _ in range(100000)])


# --------------------------------------------------------------------------- Thu 17
@problem("p17e1", "anagram", "Thu 17 Dec", "easy", 15, "counting", "Same bytes, different order", """
Return 1 if t is a rearrangement of s (same letters, same counts), else 0.

Input
  s
  t

Output
  1 or 0

Constraints
  1 <= |s|, |t| <= 10^6, lowercase letters

Sample
  listen silent -> 1
  rat car       -> 0
""", """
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
	printf("%d\\n", isAnagram(s, t));
	free(t);
	free(s);
	return 0;
}
""")
def g(rng):
    def t(s, u):
        return f"{s}\n{u}\n", "1" if Counter(s) == Counter(u) else "0"
    yield t("listen", "silent")
    yield t("rat", "car")
    yield t("a", "ab")
    s = "".join(rng.choice("abcdefghijklmnopqrstuvwxyz") for _ in range(1000000))
    l = list(s)
    rng.shuffle(l)
    yield t(s, "".join(l))
    l[0] = "a" if l[0] != "a" else "b"
    yield t(s, "".join(l))


@problem("p17e2", "majority", "Thu 17 Dec", "easy", 15, "Boyer-Moore voting", "The dominant error code", """
One error code appears more than n/2 times in a. Return it.

Input
  n
  a[0] ... a[n-1]

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  |a[i]| <= 10^9, a majority element always exists

Sample
  7
  2 2 1 1 1 2 2
  -> 2

Can you do it in O(n) time and O(1) extra memory?
""", ARR_MAIN.replace("int main", "int majority(int n, int *a)\n{\n\t(void)n;\n\t(void)a;\n\treturn 0;\n}\n\nint main") + """	printf("%d\\n", majority(n, a));
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a):
        return f"{len(a)}\n{ints(a)}\n", str(Counter(a).most_common(1)[0][0])
    yield t([2, 2, 1, 1, 1, 2, 2])
    yield t([-5])
    n = 200000
    a = [-10**9] * (n // 2 + 1) + [rng.randint(-10**9, 10**9) for _ in range(n - n // 2 - 1)]
    rng.shuffle(a)
    yield t(a)
    a = [7] * (n // 2 + 1) + list(range(n - n // 2 - 1))
    yield t(a)


@problem("p17m1", "knapsack", "Thu 17 Dec", "medium", 40, "0/1 knapsack DP", "Features in the boot budget", """
n optional boot features each cost w[i] milliseconds and give value v[i].
Choose a subset (each at most once) with total cost <= W that maximizes the
total value.

Input
  n W
  w[0] v[0]
  ...

Output
  one integer

Constraints
  1 <= n <= 100
  1 <= W <= 2*10^4
  1 <= w[i] <= 2*10^4
  1 <= v[i] <= 10^9

Sample
  4 7
  1 1
  3 4
  4 5
  5 7
  -> 9             (3 + 4)

Hidden tests: n = 100 (trying all subsets is 2^100); values overflow int.
""", """
long long knapsack(int n, int W, int *w, int *v)
{
	(void)n;
	(void)W;
	(void)w;
	(void)v;
	return 0;
}

int main(void)
{
	int n, W;

	if (scanf("%d %d", &n, &W) != 2)
		return 1;
	int *w = malloc(sizeof(*w) * (size_t)n);
	int *v = malloc(sizeof(*v) * (size_t)n);
	if (!w || !v)
		return 1;
	for (int i = 0; i < n; i++)
		if (scanf("%d %d", &w[i], &v[i]) != 2)
			return 1;
	printf("%lld\\n", knapsack(n, W, w, v));
	free(v);
	free(w);
	return 0;
}
""")
def g(rng):
    def t(W, items):
        dp = [0] * (W + 1)
        for w, v in items:
            for c in range(W, w - 1, -1):
                if dp[c - w] + v > dp[c]:
                    dp[c] = dp[c - w] + v
        return f"{len(items)} {W}\n" + "".join(f"{w} {v}\n" for w, v in items), str(dp[W])
    yield t(7, [(1, 1), (3, 4), (4, 5), (5, 7)])
    yield t(1, [(2, 100)])
    yield t(10, [(5, 10), (5, 10), (5, 10)])
    yield t(500, [(rng.randint(1, 100), rng.randint(1, 1000)) for _ in range(30)])
    yield t(20000, [(rng.randint(1, 2000), 10**9) for _ in range(100)])
    yield t(20000, [(rng.randint(100, 20000), rng.randint(1, 10**9)) for _ in range(100)])


@problem("p17m2", "lis", "Thu 17 Dec", "medium", 40, "LIS in O(n log n)", "Longest rising frequency run", """
Return the length of the longest strictly increasing subsequence of a
(not necessarily contiguous).

Input
  n
  a[0] ... a[n-1]

Output
  one integer

Constraints
  1 <= n <= 2*10^5
  |a[i]| <= 10^9

Sample
  8
  10 9 2 5 3 7 101 18
  -> 4             (2 3 7 18)

Hidden tests: n = 2*10^5 (the O(n^2) DP is too slow).
""", ARR_MAIN.replace("int main", "int lis(int n, int *a)\n{\n\t(void)n;\n\t(void)a;\n\treturn 0;\n}\n\nint main") + """	printf("%d\\n", lis(n, a));
	free(a);
	return 0;
}
""")
def g(rng):
    def t(a):
        tails = []
        for x in a:
            i = bisect_left(tails, x)
            if i == len(tails):
                tails.append(x)
            else:
                tails[i] = x
        return f"{len(a)}\n{ints(a)}\n", str(len(tails))
    yield t([10, 9, 2, 5, 3, 7, 101, 18])
    yield t([3])
    yield t([5, 5, 5])
    yield t([rng.randint(-100, 100) for _ in range(3000)])
    yield t(list(range(200000)))
    yield t([rng.randint(-10**9, 10**9) for _ in range(200000)])


HEADER = """/*
 * {pid} ({day}) — {level}, {topic}. HackerRank style. Time box: {minutes} minutes.
 *
 * {title}
 *
{body}
 *
 *   ./run.sh {pid}          ASAN=1 ./run.sh {pid}
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

"""


def main():
    index = ["# Daily DSA practice — 2 easy, 2 medium", "",
             "Solve each stub's function only; `main` already reads input. Judge: `./run.sh <id>` (2 s per test, -O2).",
             "Order each day: easy 1, easy 2, medium 1, medium 2. Stop at the time box; note what was missing.", ""]
    for i, p in enumerate(P):
        rng = random.Random(1000 + i)
        body = "\n".join(" * " + line if line else " *" for line in p["statement"].split("\n"))
        src = HEADER.format(body=body, **p) + p["stub"] + "\n"
        (HR / f"{p['pid']}-{p['slug']}.c").write_text(src)
        d = HR / "tests" / p["pid"]
        d.mkdir(parents=True, exist_ok=True)
        for old in d.iterdir():
            old.unlink()
        for k, (inp, out) in enumerate(p["gen"](rng), 1):
            (d / f"{k:02d}.in").write_text(inp)
            (d / f"{k:02d}.out").write_text(out.rstrip("\n") + "\n")
        if i == 0 or P[i - 1]["day"] != p["day"]:
            index += ["", f"## {p['day']}", "", "| ID | Level | Topic | Problem | Time box |", "|---|---|---|---|---|"]
        index.append(f"| `{p['pid']}` | {p['level']} | {p['topic']} | {p['title']} | {p['minutes']} min |")
        print(p["pid"], "ok")
    (HR / "DAILY.md").write_text("\n".join(index) + "\n")


if __name__ == "__main__":
    main()
