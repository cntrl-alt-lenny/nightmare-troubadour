typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

u32 func_0204a424(const u8 *begin, const u8 *pos, u32 left, u16 *outDistance) {
    const u8 *candidate;
    const u8 *ahead;
    const u8 *behind;
    u16 bestDistance;
    u8 best = 2;
    u8 run;

    if (left < 3) {
        return 0;
    }
    candidate = pos - 0x1000;
    if (candidate < begin) {
        candidate = begin;
    }
    while (pos - candidate >= 2) {
        ahead = pos;
        while (ahead[0] != candidate[0] || ahead[1] != candidate[1] || ahead[2] != candidate[2]) {
            candidate++;
            if (pos - candidate < 2) {
                goto finishSearch;
            }
        }
        behind = candidate + 3;
        ahead += 3;
        run = 3;
        while (*ahead == *behind) {
            run++;
            ahead++;
            behind++;
            if (run == 18) {
                break;
            }
            if (ahead - pos >= left) {
                break;
            }
        }
        if (run > best) {
            best = run;
            bestDistance = pos - candidate;
            if (run == 18) {
                break;
            }
        }
        candidate++;
    }
finishSearch: /* Leave both search loops and report the best run so far. */
    if (best < 3) {
        return 0;
    }
    *outDistance = bestDistance;
    return best;
}
