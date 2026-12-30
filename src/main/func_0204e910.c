typedef struct Link {
    struct Link *prev;
    struct Link *next;
} Link;

void func_0204e910(Link *link) {
    Link *prev = link->prev;
    Link *next = link->next;

    if (prev != 0) {
        prev->next = next;
    }
    if (next != 0) {
        next->prev = prev;
    }
    link->prev = 0;
    link->next = link->prev;
}
