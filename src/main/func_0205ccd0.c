typedef unsigned char u8;

typedef struct {
    char sign;
    char pad1;
    short power10;
    u8 used;
    u8 digits[32];
} BaseTen;

static inline void RoundDifference(const BaseTen *smaller, const u8 *cut, u8 *first, u8 *to,
                                   int used, int shift) {
    u8 *lender;
    int borrow;

    if (used < smaller->used) {
        borrow = 0;
        if (*cut < 5) {
            borrow = 1;
        } else if (*cut == 5) {
            const u8 *stop = smaller->digits + smaller->used;

            for (cut++; cut < stop; cut++) {
                if (*cut != 0) {
                    return;
                }
            }
            to = first + used + shift - 1;
            if (*to & 1) {
                borrow = 1;
            }
        }
        if (borrow) {
            if (*to < 1) {
                lender = to - 1;
                while (*lender == 0) {
                    lender--;
                }
                while (lender != to) {
                    (*lender)--;
                    *++lender += 10;
                }
            }
            (*to)--;
        }
    }
}

/* difference = larger - smaller, where `larger` must not be the smaller one.
 * Digits of `smaller` beyond the 32nd place only decide the rounding. */
void func_0205ccd0(BaseTen *difference, const BaseTen *larger, const BaseTen *smaller) {
    int shift;
    u8 *first;
    u8 *to;
    int used;
    const u8 *subtrahend;
    const u8 *from;
    const u8 *cut;
    u8 *end;
    u8 *store;
    u8 *lead;
    u8 dropped;
    u8 *start;
    u8 *last;
    u8 *lender;
    int count;

    *difference = *larger;
    if (smaller->digits[0] == 0) {
        return;
    }
    count = difference->used;
    if (count < smaller->used) {
        count = smaller->used;
    }
    shift = difference->power10 - smaller->power10;
    count += shift;
    if (count > 32) {
        count = 32;
    }
    while (difference->used < count) {
        difference->digits[difference->used++] = 0;
    }
    first = difference->digits;
    to = first + count;
    if (smaller->used + shift < count) {
        to = first + (smaller->used + shift);
    }
    subtrahend = smaller->digits;
    from = subtrahend + (to - first - shift);
    cut = from;
    while (to > first && from > subtrahend) {
        to--;
        from--;
        if (*to < *from) {
            lender = to - 1;
            while (*lender == 0) {
                lender--;
            }
            while (lender != to) {
                (*lender)--;
                *++lender += 10;
            }
        }
        *to -= *from;
    }
    used = cut - subtrahend;
    RoundDifference(smaller, cut, first, to, used, shift);
    lead = first;
    while (*lead == 0) {
        lead++;
    }
    if (lead > first) {
        dropped = lead - first;
        difference->power10 -= dropped;
        end = first + difference->used;
        for (store = first; lead < end; store++, lead++) {
            *store = *lead;
        }
        difference->used -= dropped;
    }
    start = difference->digits;
    last = start + difference->used;
    while (last > start) {
        if (*--last != 0) {
            break;
        }
    }
    difference->used = last - start + 1;
}
