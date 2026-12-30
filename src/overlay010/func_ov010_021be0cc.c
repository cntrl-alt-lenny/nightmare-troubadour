#include "game/main_shared.h"
#include "game/ov003_shared.h"
#include "game/ov010_shared.h"
#include "game/script_player.h"

typedef struct {
    Ov003ScrollBarPart14 rects[5];
} RectTable;

extern HeapInfo data_02096f64;
extern char data_0208edc0[];
extern Ov010_021bf204 data_ov010_021c0870;
extern char data_ov010_021c0844[];
extern Ov003ScrollBar data_ov003_021bb310;
extern RectTable data_ov010_021bfa60;

extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *heap, int p);
extern int func_0201efbc(void *ptr);
extern Script *func_0201f130(void *entry);
extern int func_ov010_021bc54c(Ov010_021bbeb0 *arg0, int show);
extern int func_ov010_021bc4b0(Ov010_021bbeb0 *arg0);
extern int func_ov010_021bc47c(Ov010_021bbeb0 *arg0);
extern int func_ov010_021bc170(Ov010_021bbeb0 *arg0);
extern int func_ov010_021bbeb0(Ov010_021bbeb0 *arg0);
extern int func_ov010_021bb96c(Ov010_021bbeb0 *arg0);
extern int func_020202b8(int index, char *text);
extern int func_ov010_021bf28c(void *self, int value);
extern int func_ov010_021bf280(void *self, int value);
extern int func_ov010_021bf274(void *self, int value);
extern int func_ov010_021bf2dc(void *self, int value);
extern int func_ov010_021bf370(Ov010_021bf204 *self, int value);
extern int func_ov010_021bf35c(void *self, int value);
extern int func_ov010_021beb20(void *self, int value);
extern int func_ov003_021b8ab4(Ov003ScrollBar *bar);

int func_ov010_021be0cc(Ov010_021bbeb0 *self) {
    void *entries;
    int index;
    int i;

    entries = self->unk2b0;
    if (entries != 0) {
        func_02007320(entries);
        NNS_FndFreeToExpHeap((char *)data_02096f64.unk2c, (int)entries);
        self->unk2b0 = 0;
    }
    if (self->unk4 != 0) {
        func_0201efbc(self->unk4);
        self->unk4 = 0;
    }
    if (self->script == 0) {
        self->script = func_0201f130(data_0208edc0);
        Script_Start(self->script);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 2), 0, 0);
    ScriptObject_SetValue(Script_FindObject(self->script, 5, 0), 0, 0);
    func_ov010_021bc54c(self, 1);
    if (self->unk38 == 0) {
        func_ov010_021bc4b0(self);
        self->unk38 = 1;
    }
    func_ov010_021bc47c(self);
    func_ov010_021bc170(self);
    func_ov010_021bbeb0(self);
    func_ov010_021bb96c(self);
    func_020202b8(0, self->unk2bc);
    self->unk2dc[0] = 0;
    func_020202b8(1, self->unk2dc);
    for (i = 0; i < 0x48; i++) {
        char *text = self->unk2fc[i];

        text[0] = 0;
        func_020202b8(i + 2, text);
    }
    index = self->unk18 + self->unk14;
    func_ov010_021bf28c(&data_ov010_021c0870, self->unkac[index]);
    func_ov010_021bf280(&data_ov010_021c0870, self->unk108[index]);
    func_ov010_021bf274(&data_ov010_021c0870, self->unk50[index] <= 0 ? 1 : 0);
    func_ov010_021bf2dc(&data_ov010_021c0870, self->unk50[index] > 0 ? 1 : 0);
    func_ov010_021bf370((Ov010_021bf204 *)&data_ov010_021c0870, self->unk50[index]);
    func_ov010_021bf35c(&data_ov010_021c0870, 0);
    func_ov010_021beb20(data_ov010_021c0844, 0);
    self->unk3c = 1;
    if (self->unk40 != 0) {
        Ov003ScrollBar *bar = &data_ov003_021bb310;
        RectTable table = data_ov010_021bfa60;

        func_ov003_021b8ab4(&data_ov003_021bb310);
        data_ov003_021bb310.unk0 = 0;
        for (i = 0; i < 5; i++) {
            bar->unk14[i].unk0 = table.rects[i].unk0;
            bar->unk14[i].unk2 = table.rects[i].unk2;
            bar->unk14[i].unk4 = table.rects[i].unk4;
            bar->unk14[i].unk6 = table.rects[i].unk6;
        }
        bar->unk4 = self->unk18;
        bar->unk8 = self->unk4c - 6;
        bar->unkC = 6;
        bar->unk10 = self->unk14;
    }
    self->unk48 = 0;
    return 1;
}
