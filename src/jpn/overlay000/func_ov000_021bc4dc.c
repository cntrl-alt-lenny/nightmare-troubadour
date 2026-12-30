#include "../game/ov000_shared.h"

typedef struct {
    u32 id : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 13;
} Entry;

typedef int (*CompareFunc)(const void *left, const void *right);

extern void func_ov000_021bc660(int order, void *base, int count);
extern int func_ov000_021bc380(const void *left, const void *right);
extern int func_ov000_021bc328(const void *left, const void *right);
extern int func_ov000_021bc2d0(const void *left, const void *right);
extern int func_ov000_021bc27c(const void *left, const void *right);
extern int func_ov000_021bc24c(const void *left, const void *right);
extern int func_ov000_021bc218(const void *left, const void *right);
extern int func_ov000_021bc1d8(const void *left, const void *right);
extern int func_ov000_021bc1a8(const void *left, const void *right);
extern int func_ov000_021bc178(const void *left, const void *right);
extern void DC_StoreRange(const void *start, u32 size);

void func_ov000_021bc4dc(int mode, void *record, int count, int arg3) {
    Entry *entries = record;
    Ov000_0225a858 *state = &data_ov000_0226f6d8;
    int kind = entries[0].unk0_16;

    if (count > 1) {
        switch (arg3) {
        case 0:
            func_ov000_021bc660(mode, entries, count);
            break;
        case 1: {
            int start = 0;
            int end = 1;
            CompareFunc compare;

            switch (state->unk26AC[kind]) {
            case 1:
                compare = func_ov000_021bc380;
                break;
            case 2:
                compare = func_ov000_021bc328;
                break;
            case 3:
                compare = func_ov000_021bc2d0;
                break;
            case 6:
                compare = func_ov000_021bc27c;
                break;
            case 5:
                compare = func_ov000_021bc24c;
                break;
            case 4:
                compare = func_ov000_021bc218;
                break;
            case 7:
                compare = func_ov000_021bc1d8;
                break;
            case 9:
                compare = func_ov000_021bc1a8;
                break;
            case 8:
                compare = func_ov000_021bc178;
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
                func_ov000_021bc660(mode, &entries[start], end - start);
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
