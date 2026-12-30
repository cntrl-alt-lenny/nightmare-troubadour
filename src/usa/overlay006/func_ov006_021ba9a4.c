#include <nnsys/fnd_heap.h>
#include "../game/main_shared.h"
#include "../game/ov003_shared.h"
#include "../game/ov006_shared.h"

typedef struct Node Node;

typedef struct {
    Ov003ScrollBarPart14 rects[5];
} RectTable;

extern RectTable data_ov006_021bd05c;

extern void func_02007244(void *p);
extern int func_ov006_021ba968(Ov006_021bb7dc *self, int arg);
extern void func_02007488(void *arg0, int arg1);
extern int func_ov003_021b6a14(Ov003ScrollBar *bar);

int func_ov006_021ba9a4(Ov006_021bb7dc *self) {
    Ov006NodeEntry *entries;
    int cursor;
    int position;
    int i;

    entries = self->unk6C;
    if (entries != 0) {
        func_02007244(entries);
        NNS_FndFreeToExpHeap(data_020956a4.unk2c, entries);
        self->unk6C = 0;
    }
    self->unk70 = func_ov006_021ba968(self, 0);
    entries = NNS_FndAllocFromExpHeapEx(data_020956a4.unk2c, self->unk70 * sizeof(Ov006NodeEntry), 4);
    if (entries != 0) {
        func_02007488(entries, 0);
    }
    self->unk6C = entries;
    func_ov006_021ba968(self, 1);
    self->unk4C = self->unk70 - 1 > 8 ? 1 : 0;
    if (self->unk24 == 0) {
        cursor = self->unk28;
        position = self->unk30;
    } else {
        cursor = self->unk2C;
        position = self->unk34;
    }
    if (self->unk4C != 0) {
        Ov003ScrollBar *bar = &data_ov003_021b9270;
        RectTable table = data_ov006_021bd05c;

        func_ov003_021b6a14(&data_ov003_021b9270);
        data_ov003_021b9270.unk0 = 0;
        for (i = 0; i < 5; i++) {
            bar->unk14[i].unk0 = table.rects[i].unk0;
            bar->unk14[i].unk2 = table.rects[i].unk2;
            bar->unk14[i].unk4 = table.rects[i].unk4;
            bar->unk14[i].unk6 = table.rects[i].unk6;
        }
        bar->unk4 = position;
        bar->unk8 = self->unk70 - 9;
        bar->unkC = 8;
        bar->unk10 = cursor;
    }
    return 1;
}
