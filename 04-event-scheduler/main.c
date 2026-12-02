#include "../common/input.h"
#include <limits.h>

#define CAPACITY 30

typedef struct {
    int order;
    char name;
} Event;

typedef struct {
    Event data[CAPACITY + 1];
    int size;
} Heap;

static void swap(Event *a, Event *b)
{
    Event tmp = *a;
    *a = *b;
    *b = tmp;
}

static int valid(const Heap *h)
{
    if (h->size < 0 || h->size > CAPACITY)
        return 0;

    for (int i = 2; i <= h->size; ++i)
        if (h->data[i / 2].order >
            h->data[i].order)
            return 0;

    return 1;
}

static int insert(Heap *h, Event e)
{
    if (h->size >= CAPACITY)
        return 0;

    int i = ++h->size;
    h->data[i] = e;

    while (i > 1 &&
           h->data[i].order <
           h->data[i / 2].order) {
        swap(&h->data[i], &h->data[i / 2]);
        i /= 2;
    }

    return valid(h);
}

static int extract(Heap *h, Event *out)
{
    if (h->size == 0)
        return 0;

    *out = h->data[1];

    h->data[1] = h->data[h->size--];

    int i = 1;

    while (2 * i <= h->size) {
        int child = 2 * i;

        if (child + 1 <= h->size &&
            h->data[child + 1].order <
            h->data[child].order)
            ++child;

        if (h->data[i].order <=
            h->data[child].order)
            break;

        swap(&h->data[i], &h->data[child]);
        i = child;
    }

    return valid(h);
}

static int add_event(Heap *h, Event e, int high)
{
    int overlap = 0;

    if (h->size >= CAPACITY)
        return 0;

    for (int i = 1; i <= h->size; ++i) {
        if (h->data[i].name == e.name)
            return 0;

        if (h->data[i].order == e.order)
            overlap = 1;
    }

    if (overlap) {
        if (!high && e.order == INT_MAX)
            return 0;

        int threshold = high
            ? e.order
            : e.order + 1;

        for (int i = 1; i <= h->size; ++i)
            if (h->data[i].order >= threshold &&
                h->data[i].order == INT_MAX)
                return 0;

        for (int i = 1; i <= h->size; ++i)
            if (h->data[i].order >= threshold)
                ++h->data[i].order;

        e.order = threshold;
    }

    return insert(h, e);
}

int main(void)
{
    Heap h = {0};
    int high, n;

    if (!read_int(&high, 0, 1) ||
        !read_int(&n, 0, 26))
        return invalid_input();

    for (int i = 0; i < n; ++i) {
        Event e;
        char name[8];

        if (!read_token(name, sizeof name) ||
            name[0] < 'A' ||
            name[0] > 'Z' ||
            name[1] != '\0' ||
            !read_int(&e.order, 1, 1000000))
            return invalid_input();

        e.name = name[0];

        if (!add_event(&h, e, high))
            return invalid_input();
    }

    if (h.size == 0)
        puts("EMPTY");

    while (h.size > 0) {
        Event e;

        if (!extract(&h, &e))
            return 1;

        printf("%c %d\n", e.name, e.order);
    }

    return 0;
}
