#include "../game/ov003_shared.h"
#include "../game/main_shared.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Script Script;

extern const char data_ov003_021b7730[];
extern unsigned int Touch_IsHeld(void);
extern u32 func_02006488(void);
extern void Touch_GetPoint(int *x, int *y);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern u32 Card_GetId(int index);
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov003_021b4580(Ov003_021b6be8 *self) {
    int scroll = 0;
    u16 held = data_02093340.unk44;
    u16 repeat = data_02093340.unk46;
    int moved = 0;
    int i, j;
    void *object;

    if (Touch_IsHeld() || func_02006488()) {
        int touchX, touchY;

        Touch_GetPoint(&touchX, &touchY);
        j = (touchX - 0x1c) / 20;
        i = touchY / 32;
        if (j >= 0 && j < 10 && i >= 0 && i < 6) {
            self->unkAFC = j;
            self->unkB00 = i;
            moved = 1;
        }
    } else if (held & 0x400) {
        func_ov003_021b5868(&data_ov003_021b8fa4, func_ov003_021b5860(&data_ov003_021b8fa4) == 0);
    } else if (held & 0x800) {
        func_ov003_021b57dc(&data_ov003_021b8fa4, func_ov003_021b57d4(&data_ov003_021b8fa4) == 0);
    } else if (repeat & 0xf0) {
        if (repeat & 0x20) {
            self->unkAFC--;
            if (self->unkAFC < 0) {
                self->unkAFC = 9;
            }
        } else if (repeat & 0x10) {
            self->unkAFC++;
            if (self->unkAFC >= 10) {
                self->unkAFC = 0;
            }
        } else if (repeat & 0x40) {
            self->unkB00--;
            if (self->unkB00 < 0) {
                self->unkB00 = 0;
                if (self->unkB04 > 0) {
                    scroll = -1;
                }
            }
        } else if (repeat & 0x80) {
            self->unkB00++;
            if (self->unkB00 >= 6) {
                self->unkB00 = 5;
                if (self->unkB04 < 0x66) {
                    scroll = 1;
                }
            }
        }
        moved = 1;
    }

    if (moved) {
        object = Script_FindObject(self->unk0, 5, 0);
        ScriptObject_SetValue(object, 3, self->unkAFC * 20 + 0x26);
        ScriptObject_SetValue(object, 4, self->unkB00 * 32 + 0x10);
        ScriptObject_SetValue(object, 0, 0x81);
    }

    if (scroll != 0) {
        int index;
        int flags;
        int newRow = (self->unkB04 + 6) % 7;
        int x, y;

        for (i = 0; i < 7; i++) {
            flags = 0x101;
            if (i == newRow) {
                flags |= 0xc0;
            }
            for (j = 0; j < 10; j++) {
                index = i * 10 + j;
                object = Script_FindObject(self->unk0, 5, index + 2);
                if (i == newRow) {
                    Ov003_021b6be8PartC *item;
                    int card;

                    x = j * 20 + 0x26;
                    y = (scroll > 0 ? 6 : -1) * 32 + 0x10;
                    ScriptObject_SetValue(object, 3, x);
                    ScriptObject_SetValue(object, 4, y);
                    item = &self->unkC[index];
                    card = (self->unkB04 + (scroll > 0 ? 6 : -1)) * 10 + 1 + j;
                    item->unk20 = card >= 0x434 ? 0 : Card_GetId(card);
                    sprintf(item->unk0, data_ov003_021b7730, item->unk20);
                } else {
                    x = ScriptObject_GetValueThunk(object, 3);
                    y = ScriptObject_GetValueThunk(object, 4);
                }
                ScriptObject_SetValue(object, 6, x);
                ScriptObject_SetValue(object, 7, y + (scroll < 0 ? 0x20 : -0x20));
                ScriptObject_SetValue(object, 0, flags);
            }
        }
    }

    func_ov003_021b58f8(&data_ov003_021b8fa4,
        self->unkC[(self->unkB04 + self->unkB00) % 7 * 10 + self->unkAFC].unk20);
    if (scroll != 0) {
        self->unkB04 += scroll;
    }
    return scroll != 0;
}
