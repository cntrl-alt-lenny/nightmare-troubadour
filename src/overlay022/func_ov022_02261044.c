#include "game/memory_clear.h"
#include "game/wireless_parent.h"
#include "game/ov022_shared.h"

typedef unsigned char u8;

typedef struct {
    char pad0[0x4b];
    u8 unk4b;
    char pad4c[4];
    Ov022_02267e44Part9C unk50;
} ParentInfoView;

extern ParentInfo *Wireless_GetParent(int i);
extern void Copy32(const void *src, void *dst, unsigned int size);

int func_ov022_02261044(int index, Ov022_02267e44Part9C *row) {
    ParentInfoView *parent = (ParentInfoView *)Wireless_GetParent(index);

    if (parent != 0) {
        if (row != 0) {
            Copy32(&parent->unk50, row, sizeof(Ov022_02267e44Part9C));
            if (row->unk0 == 1 && (parent->unk4b & 1) == 0) {
                row->unk0 = 2;
            }
        }
        return 1;
    }
    if (row != 0) {
        MI_CpuClear32(row, sizeof(Ov022_02267e44Part9C));
    }
    return 0;
}
