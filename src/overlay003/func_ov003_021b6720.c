typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

typedef struct {
    char unk0[0x20];
    int unk20;
    char pad24[4];
} Unk021b6720Item;

typedef struct {
    Script *unk0;
    char pad4[8];
    Unk021b6720Item unkc[70];
    int unkafc;
    int unkb00;
    int unkb04;
} Unk021ba710;

extern Unk02094c60 data_02094c60;
extern char data_ov003_021bb224[];
extern const char data_ov003_021b9990[];
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern char *func_ov003_021b7a74(void *self);
extern int func_ov003_021b7a7c(void *self, int arg1);
extern char *func_ov003_021b79e8(void *self);
extern int func_ov003_021b79f0(void *self, int value);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern u32 Card_GetId(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov003_021b7b0c(void *self, int card);

int func_ov003_021b6720(Unk021ba710 *self) {
    int scroll = 0;
    u16 held = data_02094c60.unk44;
    u16 repeat = data_02094c60.unk46;
    int moved = 0;
    int i, j;
    void *object;

    if (Touch_IsHeld() || func_02006590()) {
        int touchX, touchY;

        Touch_GetPoint(&touchX, &touchY);
        j = (touchX - 0x1c) / 20;
        i = touchY / 32;
        if (j >= 0 && j < 10 && i >= 0 && i < 6) {
            self->unkafc = j;
            self->unkb00 = i;
            moved = 1;
        }
    } else if (held & 0x400) {
        func_ov003_021b7a7c(data_ov003_021bb224, func_ov003_021b7a74(data_ov003_021bb224) == 0);
    } else if (held & 0x800) {
        func_ov003_021b79f0(data_ov003_021bb224, func_ov003_021b79e8(data_ov003_021bb224) == 0);
    } else if (repeat & 0xf0) {
        if (repeat & 0x20) {
            self->unkafc--;
            if (self->unkafc < 0) {
                self->unkafc = 9;
            }
        } else if (repeat & 0x10) {
            self->unkafc++;
            if (self->unkafc >= 10) {
                self->unkafc = 0;
            }
        } else if (repeat & 0x40) {
            self->unkb00--;
            if (self->unkb00 < 0) {
                self->unkb00 = 0;
                if (self->unkb04 > 0) {
                    scroll = -1;
                }
            }
        } else if (repeat & 0x80) {
            self->unkb00++;
            if (self->unkb00 >= 6) {
                self->unkb00 = 5;
                if (self->unkb04 < 0x66) {
                    scroll = 1;
                }
            }
        }
        moved = 1;
    }

    if (moved) {
        object = Script_FindObject(self->unk0, 5, 0);
        ScriptObject_SetValue(object, 3, self->unkafc * 20 + 0x26);
        ScriptObject_SetValue(object, 4, self->unkb00 * 32 + 0x10);
        ScriptObject_SetValue(object, 0, 0x81);
    }

    if (scroll != 0) {
        int index;
        int flags;
        int newRow = (self->unkb04 + 6) % 7;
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
                    Unk021b6720Item *item;
                    int card;

                    x = j * 20 + 0x26;
                    y = (scroll > 0 ? 6 : -1) * 32 + 0x10;
                    ScriptObject_SetValue(object, 3, x);
                    ScriptObject_SetValue(object, 4, y);
                    item = &self->unkc[index];
                    card = (self->unkb04 + (scroll > 0 ? 6 : -1)) * 10 + 1 + j;
                    item->unk20 = card >= 0x434 ? 0 : Card_GetId(card);
                    sprintf(item->unk0, data_ov003_021b9990, item->unk20);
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

    func_ov003_021b7b0c(data_ov003_021bb224,
        self->unkc[(self->unkb04 + self->unkb00) % 7 * 10 + self->unkafc].unk20);
    if (scroll != 0) {
        self->unkb04 += scroll;
    }
    return scroll != 0;
}
