#include <nnsys/fnd_heap.h>
#include "../game/ov020_dialog.h"
#include "../game/ov000_object.h"

extern void func_ov020_0225cd68(Ov020Dialog *dialog, int index);
extern void func_ov020_0225ca98(Ov020Dialog *dialog);

extern void *data_020956d0;

extern int func_ov020_0226025c(Ov020Dialog *dialog, int index);
extern u16 Card_GetSortOrder(int id);
extern int Card_GetAttack(int id);
extern int Card_IsMonster(int id);
extern int Card_GetDefence(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);
extern void func_02007488(void *block, int group);
extern void func_ov020_0225c6bc(Ov020Dialog *list, int lo, int hi);
extern void func_02007244(void *buffer);

static inline void *AllocForGroup(void **heap, int size, int align, int group) {
    void *block = NNS_FndAllocFromExpHeapEx(*heap, size, align);

    if (block) {
        func_02007488(block, group);
    }
    return block;
}

static inline void FreeBlock(void **heap, void *block) {
    func_02007244(block);
    NNS_FndFreeToExpHeap(*heap, block);
}

void func_ov020_0225c318(Ov020Dialog *dialog, int mode) {
    int i, id, value;
    void **heap;

    dialog->sort = mode;
    switch (-dialog->mode) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        if (mode == 0) {
            mode = 1;
        }
        dialog->sorted = dialog->sorted60;
        break;
    }
    switch (mode) {
    case 0:
        for (i = 0; i < dialog->count; i++) {
            dialog->sorted[i].unk02 = dialog->sorted[i].unk00;
        }
        break;
    case 1:
        for (i = 0; i < dialog->count; i++) {
            dialog->sorted[i].unk02 = Card_GetSortOrder(func_ov020_0226025c(dialog, i));
        }
        break;
    case 2:
        for (i = 0; i < dialog->count; i++) {
            id = func_ov020_0226025c(dialog, i);
            value = Card_GetAttack(id);
            dialog->sorted[i].unk02 = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case 3:
        for (i = 0; i < dialog->count; i++) {
            id = func_ov020_0226025c(dialog, i);
            value = Card_GetDefence(id);
            dialog->sorted[i].unk02 = 0xffff - value - Card_IsMonster(id);
        }
        break;
    case 4:
        for (i = 0; i < dialog->count; i++) {
            dialog->sorted[i].unk02 = 0xffff - Card_GetLevel(func_ov020_0226025c(dialog, i));
        }
        break;
    case 5:
        for (i = 0; i < dialog->count; i++) {
            dialog->sorted[i].unk02 = Card_GetFrame(func_ov020_0226025c(dialog, i));
        }
        break;
    case 6:
        for (i = 0; i < dialog->count; i++) {
            dialog->sorted[i].unk02 = Card_GetAttribute(func_ov020_0226025c(dialog, i));
        }
        break;
    case 7:
        for (i = 0; i < dialog->count; i++) {
            id = func_ov020_0226025c(dialog, i);
            value = Card_GetType(id);
            dialog->sorted[i].unk02 = (value << 4) + Card_GetIcon(id);
        }
        break;
    }
    heap = &data_020956d0;
    dialog->unk5c = AllocForGroup(heap, (dialog->count / 2 + 1) * 4, 4, 0);
    func_ov020_0225c6bc(dialog, 0, dialog->count - 1);
    for (i = 0; i < dialog->count; i++) {
        dialog->sorted[i].unk00 &= 0xffff;
    }
    FreeBlock(heap, dialog->unk5c);
    switch (-dialog->mode) {
    case 0x4a:
    case 0x4b:
    case 0x4c:
        dialog->sorted = 0;
        break;
    }
    dialog->unk24 = 0;
    dialog->index = dialog->unk24;
    func_ov020_0225cd68(dialog, 0);
    dialog->slider.top = dialog->unk24;
    func_ov020_0225ca98(dialog);
}
