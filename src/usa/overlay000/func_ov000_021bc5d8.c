#include "../game/ov000_shared.h"

typedef struct {
    u32 id : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 13;
} Entry;

typedef int (*CompareFunc)(const void *left, const void *right);

extern void func_ov000_021bc75c(int order, void *base, int count);
extern int func_ov000_021bc47c(const void *left, const void *right);
extern int func_ov000_021bc424(const void *left, const void *right);
extern int func_ov000_021bc3cc(const void *left, const void *right);
extern int func_ov000_021bc378(const void *left, const void *right);
extern int func_ov000_021bc348(const void *left, const void *right);
extern int func_ov000_021bc314(const void *left, const void *right);
extern int func_ov000_021bc2d4(const void *left, const void *right);
extern int func_ov000_021bc2a4(const void *left, const void *right);
extern int func_ov000_021bc274(const void *left, const void *right);
extern void DC_StoreRange(const void *start, u32 size);

void func_ov000_021bc5d8(int mode, void *record, int count, int arg3) {
    Entry *entries = record;
    Ov000_0225a858 *state = &data_ov000_022718b8;
    int kind = entries[0].unk0_16;

    if (count > 1) {
        switch (arg3) {
        case 0:
            func_ov000_021bc75c(mode, entries, count);
            break;
        case 1: {
            int start = 0;
            int end = 1;
            CompareFunc compare;

            switch (state->unk26AC[kind]) {
            case 1:
                compare = func_ov000_021bc47c;
                break;
            case 2:
                compare = func_ov000_021bc424;
                break;
            case 3:
                compare = func_ov000_021bc3cc;
                break;
            case 6:
                compare = func_ov000_021bc378;
                break;
            case 5:
                compare = func_ov000_021bc348;
                break;
            case 4:
                compare = func_ov000_021bc314;
                break;
            case 7:
                compare = func_ov000_021bc2d4;
                break;
            case 9:
                compare = func_ov000_021bc2a4;
                break;
            case 8:
                compare = func_ov000_021bc274;
                break;
            case 0:
            default:
                compare = 0;
                break;
            }
            while (end < count) {
                while (end < count && compare(&entries[start], &entries[end]) == 0) {
                    end++;
                }
                func_ov000_021bc75c(mode, &entries[start], end - start);
                start = end;
                end++;
            }
            break;
        }
        }
    }
    state->unk26AC[kind] = mode;
    DC_StoreRange(entries, count * sizeof(Entry));
}
