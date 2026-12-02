#include "../common/input.h"

#define MAXN 20

typedef struct {
    int priority;
    int index;
} Process;

typedef struct {
    Process data[MAXN];
    int size;
} Stack;

static int push(Stack *s, Process p)
{
    if (s->size >= MAXN)
        return 0;

    s->data[s->size++] = p;
    return 1;
}

static int pop(Stack *s, Process *p)
{
    if (s->size == 0)
        return 0;

    *p = s->data[--s->size];
    return 1;
}

static int before(Process a, Process b)
{
    if (a.priority != b.priority)
        return a.priority < b.priority;

    return a.index < b.index;
}

int main(void)
{
    int n, target;
    Stack main_stack = {0};
    Stack temporary = {0};

    if (!read_int(&n, 1, MAXN))
        return invalid_input();

    for (int i = 0; i < n; ++i) {
        Process p;

        p.index = i;

        if (!read_int(&p.priority, 1, 9))
            return invalid_input();

        if (!push(&main_stack, p))
            return 1;
    }

    if (!read_int(&target, 0, n - 1))
        return invalid_input();

    int order = 0;
    int target_order = 0;

    printf("ORDER:");

    while (main_stack.size > 0) {
        int best = 0;

        for (int i = 1; i < main_stack.size; ++i)
            if (before(main_stack.data[i],
                       main_stack.data[best]))
                best = i;

        Process p;

        while (main_stack.size - 1 > best) {
            if (!pop(&main_stack, &p) ||
                !push(&temporary, p))
                return 1;
        }

        if (!pop(&main_stack, &p))
            return 1;

        printf(" %d", p.index);

        ++order;

        if (p.index == target)
            target_order = order;

        while (temporary.size > 0) {
            if (!pop(&temporary, &p) ||
                !push(&main_stack, p))
                return 1;
        }
    }

    printf("\nTARGET_ORDER: %d\n", target_order);

    return 0;
}
