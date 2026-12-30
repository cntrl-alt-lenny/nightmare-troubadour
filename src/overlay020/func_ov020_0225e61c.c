#include "game/ov020_dialog.h"
#include "game/ov000_object.h"

typedef union {
    u32 all;
    struct {
        u16 unk0;
        u16 unk2;
    } half;
} SortEntry;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0x14];
    int unk1c;
    int unk20;
    int unk24;
    char pad28[0x2c];
    int unk54;
    SortEntry *unk58;
    SortEntry *unk5c;
    SortEntry *unk60;
    char pad64[0x1c0];
    int unk224;
} Ov020DialogView;

extern void *data_02096f90;

extern int func_ov020_02262574(Ov020Dialog *dialog, int index);
extern u16 Card_GetSortOrder(int id);
extern int Card_GetAttack(int id);
extern int Card_IsMonster(int id);
extern int Card_GetDefence(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align);
extern void func_02007564(void *block, int group);
extern void func_ov020_0225e9c0(Ov020DialogView *list, int lo, int hi);
extern void func_02007320(Ov000TextureNode *p);
extern void NNS_FndFreeToExpHeap(void *heap, void *block);
extern void func_ov020_0225f06c(void *dialog, int index);
extern void func_ov020_0225ed9c(void *dialog);

static inline void *AllocForGroup(void **heap, int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(*heap, size, align);

    if (block) {
        func_02007564(block, group);
    }
    return block;
}

static inline void FreeBlock(void **heap, void *block) {
    func_02007320(block);
    NNS_FndFreeToExpHeap(*heap, block);
}

void func_ov020_0225e61c(Ov020DialogView *dialog, int mode) {
    int i, id, value;
    void **heap;

    dialog->unk54 = mode;
    switch (-dialog->unk4) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        if (mode == 0) {
            mode = 1;
        }
        dialog->unk58 = dialog->unk60;
        break;
    }
    switch (mode) {
    case 0:
        for (i = 0; i < dialog->unk20; i++) {
            dialog->unk58[i].half.unk2 = dialog->unk58[i].all;
        }
        break;
    case 1:
        for (i = 0; i < dialog->unk20; i++) {
            dialog->unk58[i].half.unk2 = Card_GetSortOrder(func_ov020_02262574((Ov020Dialog *)dialog, i));
        }
        break;
    case 2:
        for (i = 0; i < dialog->unk20; i++) {
            id = func_ov020_02262574((Ov020Dialog *)dialog, i);
            value = Card_GetAttack(id);
            dialog->unk58[i].half.unk2 = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case 3:
        for (i = 0; i < dialog->unk20; i++) {
            id = func_ov020_02262574((Ov020Dialog *)dialog, i);
            value = Card_GetDefence(id);
            dialog->unk58[i].half.unk2 = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case 4:
        for (i = 0; i < dialog->unk20; i++) {
            dialog->unk58[i].half.unk2 = 0xffff - Card_GetLevel(func_ov020_02262574((Ov020Dialog *)dialog, i));
        }
        break;
    case 5:
        for (i = 0; i < dialog->unk20; i++) {
            dialog->unk58[i].half.unk2 = Card_GetFrame(func_ov020_02262574((Ov020Dialog *)dialog, i));
        }
        break;
    case 6:
        for (i = 0; i < dialog->unk20; i++) {
            dialog->unk58[i].half.unk2 = Card_GetAttribute(func_ov020_02262574((Ov020Dialog *)dialog, i));
        }
        break;
    case 7:
        for (i = 0; i < dialog->unk20; i++) {
            id = func_ov020_02262574((Ov020Dialog *)dialog, i);
            value = Card_GetType(id);
            dialog->unk58[i].half.unk2 = (value << 4) + Card_GetIcon(id);
        }
        break;
    }
    heap = &data_02096f90;
    dialog->unk5c = AllocForGroup(heap, (dialog->unk20 / 2 + 1) * 4, 4, 0);
    func_ov020_0225e9c0(dialog, 0, dialog->unk20 - 1);
    for (i = 0; i < dialog->unk20; i++) {
        dialog->unk58[i].all &= 0xffff;
    }
    FreeBlock(heap, dialog->unk5c);
    switch (-dialog->unk4) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        dialog->unk58 = 0;
        break;
    }
    dialog->unk24 = 0;
    dialog->unk1c = dialog->unk24;
    func_ov020_0225f06c(dialog, 0);
    dialog->unk224 = dialog->unk24;
    func_ov020_0225ed9c(dialog);
}
