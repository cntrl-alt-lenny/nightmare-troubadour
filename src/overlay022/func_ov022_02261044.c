#include "game/memory_clear.h"
#include "game/wireless_parent.h"

typedef unsigned char u8;

typedef struct {
    int unk0;
    char pad4[0x24];
} Row;

typedef struct {
    char pad0[0x4b];
    u8 unk4b;
    char pad4c[4];
    Row unk50;
} ParentInfoView;

extern ParentInfo *Wireless_GetParent(int i);
extern void Copy32(const void *src, void *dst, unsigned int size);

int func_ov022_02261044(int index, Row *row) {
    ParentInfoView *parent = (ParentInfoView *)Wireless_GetParent(index);

    if (parent != 0) {
        if (row != 0) {
            Copy32(&parent->unk50, row, sizeof(Row));
            if (row->unk0 == 1 && (parent->unk4b & 1) == 0) {
                row->unk0 = 2;
            }
        }
        return 1;
    }
    if (row != 0) {
        MI_CpuClear32(row, sizeof(Row));
    }
    return 0;
}
