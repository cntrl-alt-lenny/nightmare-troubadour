#include "game/ov003_shared.h"
#include "game/ov005_shared.h"
#include "game/save.h"
#include "game/script_player.h"

typedef struct {
    Ov003ScrollBarPart14 rects[5];
} RectTable;

extern char data_0208cad0[];
extern char data_ov005_021c05e8[];
extern char *data_ov005_021c0468[];
extern char data_ov005_021c05f8[];
extern char data_ov005_021c0dec[];
extern char data_ov005_021c0608[];
extern RectTable data_ov005_021c0440;

extern int func_02027984(u32 pack, int *out, int capacity);
extern int func_020274c8(int cardId);
extern Script *func_0201f130(void *entry);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_020202b8(int option, char *value);
extern int func_ov003_021b8ab4(Ov003ScrollBar *bar);

static inline void setText(int index, char *name) {
    char *text = data_ov005_021c0b6c[index];

    text[0] = 0;
    sprintf(text, data_ov005_021c05f8, name);
}

int func_ov005_021bd700(Ov005_021c087c *self) {
    int cards[60];
    int count;
    int owned;
    int x;
    int slot;
    void *object;
    int i;
    int j;
    int index;

    self->unk1c8 = gSave.titles[0];
    self->unk1cc = self->unk1c8;
    self->unk1d0 = 0;
    self->unk1d8 = 0;
    for (i = 0; i < self->unk1a4; i++) {
        count = func_02027984(self->unk104[i], cards, 60);
        owned = 0;
        for (j = 0; j < count; j++) {
            if (func_020274c8(cards[j]) != 0) {
                owned++;
            }
        }
        self->unk154[i] = count == 0 ? 0 : owned * 100 / count;
    }
    if (self->script == 0) {
        self->script = func_0201f130(data_0208cad0);
        Script_Start(self->script);
    }
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 0), 0, 1);
    ScriptObject_SetValue(Script_FindObject(self->script, 4, 1), 0, 1);
    for (slot = 0, x = 0x20; slot < 5; x += 0x30, slot++) {
        object = Script_FindObject(self->script, 5, slot);
        ScriptObject_SetValue(object, 2, slot);
        ScriptObject_SetValue(object, 3, x);
        ScriptObject_SetValue(object, 4, 0x54);
        ScriptObject_SetValue(object, 15, 1);
        ScriptObject_SetValue(object, 16, 1);
        ScriptObject_SetValue(object, 0, slot < self->unk1a4 ? 0xb1 : 0);
    }
    for (i = 0; i < 5; i++) {
        char *text = self->unk14[i];

        text[0] = 0;
        sprintf(text, data_ov005_021c05e8, data_ov005_021c0468[self->unkb4[self->unk1ec + i]]);
        func_020202b8(i, text);
    }
    for (i = 0; i < 10; i++) {
        ScriptObject_SetValue(Script_FindObject(self->script, 5, i + 5), 0, 0);
    }
    func_ov005_021bbca0(self);
    func_ov005_021bbba8(self);
    func_ov005_021bba00(self);
    func_ov005_021bbd9c(self, self->unk1c8);
    data_ov005_021c0b60.unk36c = self->unk1a4;
    index = self->unk1ac;
    if (index != data_ov005_021c0b60.unk370.value) {
        data_ov005_021c0b60.unk374 = data_ov005_021c0b60.unk370;
        data_ov005_021c0b60.unk370.value = index;
        data_ov005_021c0b60.unk384 = 1;
    }
    for (i = 0; i < self->unk1a4; i++) {
        setText(i, data_ov005_021c0468[self->unkb4[i]]);
    }
    sprintf(data_ov005_021c0dec, data_ov005_021c0608, &data_ov005_021c0b6c[self->unk1ac][8]);
    data_ov005_021c0b60.unk378 = self->unk104[self->unk1ac];
    func_ov005_021bfd3c(&data_ov005_021c0ef4, self->unk154[self->unk1ac]);
    self->unk204 = 1;
    if (self->unk208 != 0) {
        Ov003ScrollBar *bar = &data_ov003_021bb310;
        RectTable table = data_ov005_021c0440;

        func_ov003_021b8ab4(&data_ov003_021bb310);
        data_ov003_021bb310.unk0 = 1;
        for (i = 0; i < 5; i++) {
            bar->unk14[i].unk0 = table.rects[i].unk0;
            bar->unk14[i].unk2 = table.rects[i].unk2;
            bar->unk14[i].unk4 = table.rects[i].unk4;
            bar->unk14[i].unk6 = table.rects[i].unk6;
        }
        bar->unk4 = self->unk1ec;
        bar->unk8 = self->unk1a4 - 5;
        bar->unkC = 5;
        bar->unk10 = self->unk1d4;
    }
    return 1;
}
