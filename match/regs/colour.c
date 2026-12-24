/* The register choice of C2.EXE 4.2 for one function, written after its behaviour.
 * regs.py loads this as a DLL; the search calls it some hundred thousand times. */
#include <stdlib.h>
#include <string.h>

#define API __declspec(dllexport)
#define MEM 0x20                                /* "register" of a range left in memory */

/* the order in which registers are handed out: eax ecx edx esi edi ebx ebp */
static const int order[7] = { 0, 1, 2, 6, 7, 3, 5 };

static int n, *first, *adj, *deg0, *prio, *fixed, *next, *deg, *stack;

/* n ranges; the neighbours of i are adj[first[i]] .. adj[first[i + 1] - 1] */
API int graph(int count, const int *f, const int *a, const int *d, const int *p, const int *r)
{
    int **v[] = { &first, &adj, &deg0, &prio, &fixed, &next, &deg, &stack };
    size_t size = sizeof(int) * (count + 1);

    n = count;
    for (int i = 0; i < 8; i++) {
        free(*v[i]);
        *v[i] = calloc(1, i == 1 ? sizeof(int) * (f[n] + 1) : size);
        if (!*v[i])
            return 0;
    }
    memcpy(first, f, size);
    memcpy(adj, a, sizeof(int) * f[n]);
    memcpy(deg0, d, sizeof(int) * n);
    memcpy(prio, p, sizeof(int) * n);
    memcpy(fixed, r, sizeof(int) * n);
    return 1;
}

/* list: the ranges to colour, head first. k: number of registers. Returns how many got none. */
API int colour(const int *list, int m, int k, int *reg)
{
    int head = m ? list[0] : -1, depth = 0, left = 0, i;

    memcpy(deg, deg0, sizeof(int) * n);
    memcpy(reg, fixed, sizeof(int) * n);
    for (i = 0; i < m; i++)
        next[list[i]] = i + 1 < m ? list[i + 1] : -1;

    while (head >= 0) {                         /* take the ranges off, cheapest first */
        int best = head, before = -1, prev = head, a;
        for (a = next[head]; a >= 0; prev = a, a = next[a]) {
            int better = deg[best] >= k ? deg[a] < k || prio[best] > prio[a]
                                        : deg[a] < k && deg[a] > deg[best];
            if (better) {
                best = a;
                before = prev;
            }
        }
        if (before < 0)
            head = next[best];
        else
            next[before] = next[best];
        stack[depth++] = best;
        for (i = first[best]; i < first[best + 1]; i++)
            deg[adj[i]]--;
    }
    while (depth) {                             /* and give out registers the other way round */
        int a = stack[--depth];
        unsigned used = 0;
        for (i = first[a]; i < first[a + 1]; i++)
            if (reg[adj[i]] != MEM)
                used |= 1u << (reg[adj[i]] & 31);
        for (i = 0; i < k && used >> order[i] & 1; i++)
            ;
        if (i < k)
            reg[a] = order[i];
        else
            left++;
    }
    return left;
}
