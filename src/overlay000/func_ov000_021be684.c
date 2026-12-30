#include "game/ov000_shared.h"

typedef struct {
    u32 id : 16;
    u32 unk0_16 : 3;
    u32 unk0_19 : 13;
} Entry;

typedef int (*CompareFunc)(const void *left, const void *right);

extern void func_ov000_021be808(int order, void *base, int count);
extern int func_ov000_021be528(const void *left, const void *right);
extern int func_ov000_021be4d0(const void *left, const void *right);
extern int func_ov000_021be478(const void *left, const void *right);
extern int func_ov000_021be424(const void *left, const void *right);
extern int func_ov000_021be3f4(const void *left, const void *right);
extern int func_ov000_021be3c0(const void *left, const void *right);
extern int func_ov000_021be380(const void *left, const void *right);
extern int func_ov000_021be350(const void *left, const void *right);
extern int func_ov000_021be320(const void *left, const void *right);
extern void DC_StoreRange(const void *start, u32 size);

void func_ov000_021be684(int mode, void *record, int count, int arg3) {
    Entry *entries = record;
    Ov000_0225a858 *state = &data_ov000_0225a858;
    int kind = entries[0].unk0_16;

    if (count > 1) {
        switch (arg3) {
        case 0:
            func_ov000_021be808(mode, entries, count);
            break;
        case 1: {
            int start = 0;
            int end = 1;
            CompareFunc compare;

            switch (state->unk26AC[kind]) {
            case 1:
                compare = func_ov000_021be528;
                break;
            case 2:
                compare = func_ov000_021be4d0;
                break;
            case 3:
                compare = func_ov000_021be478;
                break;
            case 6:
                compare = func_ov000_021be424;
                break;
            case 5:
                compare = func_ov000_021be3f4;
                break;
            case 4:
                compare = func_ov000_021be3c0;
                break;
            case 7:
                compare = func_ov000_021be380;
                break;
            case 9:
                compare = func_ov000_021be350;
                break;
            case 8:
                compare = func_ov000_021be320;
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
                func_ov000_021be808(mode, &entries[start], end - start);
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
