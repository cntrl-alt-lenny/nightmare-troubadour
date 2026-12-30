typedef unsigned short u16;

typedef struct Script Script;
struct SoundEntry;

typedef struct {
    Script *script;
    char pad4[4];
    int unk8;
    int unkc;
    char pad10[4];
    char unk14[5][0x20];
    int unkb4[20];
    int unk104[20];
    int unk154[20];
    int unk1a4;
    char pad1a8[0x2c];
    int unk1d4;
    int unk1d8;
    char pad1dc[0x10];
    int unk1ec;
    int unk1f0;
    char pad1f4[8];
    int unk1fc;
    int unk200;
    char pad204[4];
    int unk208;
} UnkStruct;

typedef struct {
    int unk0;
} UnkIndex;

/* The old index is copied as a struct: the original reads it again for the copy. */
typedef struct {
    char pad0[0x36c];
    int unk36c;
    UnkIndex unk370;
    UnkIndex unk374;
    int unk378;
    char pad37c[8];
    int unk384;
} Unk021c0b60;

typedef struct {
    char pad0[0x24];
    int unk24;
} Unk021b7a04;

typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} Rect;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    Rect unk14[5];
    char pad3c[4];
    int unk40;
} ScrollBar;

typedef struct {
    char pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

extern Unk02094c60 data_02094c60;
extern ScrollBar data_ov003_021bb310;
extern Unk021c0b60 data_ov005_021c0b60;
extern char *data_ov005_021c0468[];
extern char data_ov005_021c05e8[];
extern char data_ov005_021c0b6c[][0x20];
extern char data_ov005_021c0dec[];
extern char data_ov005_021c0608[];
extern Unk021b7a04 data_ov005_021c0ef4;

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov003_021b805c(ScrollBar *bar);
extern int func_02006498(void);
extern unsigned int Touch_IsPressed(void);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov005_021bba00(UnkStruct *self);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_ov005_021bfd3c(Unk021b7a04 *self, int value);
extern int func_ov005_021bbed0(UnkStruct *self, int arg1);

int func_ov005_021bcef0(UnkStruct *self) {
    int x;
    int y;
    ScrollBar *bar;
    int i;
    int row;
    int index;
    int oldScroll;
    int oldCursor;
    int locked;
    int changed;
    int confirm;
    int cancel;
    int scrolled;
    int pressed;
    int repeated;

    changed = 0;
    scrolled = 0;
    confirm = 0;
    cancel = 0;
    pressed = data_02094c60.unk44;
    repeated = data_02094c60.unk46;
    bar = &data_ov003_021bb310;
    if (self->unk208 != 0 && bar->unk40 != 0) {
        locked = 1;
    } else {
        locked = 0;
    }

    if (data_ov005_021c0b60.unk384 == 0 && self->unk1fc == 0) {
        if (Touch_IsHeld() || func_02006590()) {
            Touch_GetPoint(&x, &y);
            if (self->unk208 != 0) {
                oldScroll = self->unk1ec;
                oldCursor = self->unk1d4;
                func_ov003_021b805c(bar);
                self->unk1ec = bar->unk4;
                self->unk1d4 = bar->unk10;
                if (self->unk1ec != oldScroll) {
                    scrolled = 1;
                }
                if (self->unk1d4 != oldCursor) {
                    changed = 1;
                }
            }
            if (self->unk208 == 0 || bar->unk40 == 0) {
                index = (x + 0x28) / 0x30 - 1;
                row = (y + 0x2a) / 0x54 - 1;
                self->unk1d8 = 0;
                if (index >= 0 && index < 5 && index >= 0 && index < (self->unk1a4 >= 5 ? 5 : self->unk1a4) && row == 0) {
                    if (index != self->unk1d4) {
                        self->unk1d4 = index;
                        changed = 1;
                    }
                    if (self->unk208 != 0) {
                        bar->unk10 = index;
                    }
                    if (func_02006498()) {
                        if (index == self->unk1f0) {
                            self->unk8 = 0;
                            self->unk200 = 1;
                        }
                    }
                    if (Touch_IsPressed()) {
                        self->unk1f0 = index;
                    }
                } else if (Touch_IsPressed()) {
                    self->unk1f0 = -1;
                }
                if (x >= 0x50 && x < 0xb0 && y >= 0xa4 && y < 0xb8) {
                    confirm = 1;
                    self->unk1d8 = 1;
                    if (func_02006590()) {
                        self->unk8 = 0;
                        self->unk200 = 1;
                    }
                }
                if (x >= 0xe0 && x < 0xf8 && y >= 0xa4 && y < 0xbc) {
                    self->unk1d8 = 2;
                    cancel = 1;
                    if (func_02006590()) {
                        self->unk8 = 1;
                        self->unk200 = 1;
                    }
                }
            }
        } else if ((pressed & 1) && !locked) {
            self->unk8 = 0;
            confirm = 1;
            self->unk200 = 1;
        } else if ((pressed & 2) && !locked) {
            self->unk8 = 1;
            cancel = 1;
            self->unk200 = 1;
        } else if ((repeated & 0x30) && !locked) {
            self->unk1d8 = 0;
            if (self->unk1d4 < 0) {
                scrolled = 1;
                while (self->unk1d4 < 0) {
                    self->unk1d4++;
                    self->unk1ec--;
                }
            }
            if (self->unk1d4 >= 5) {
                scrolled = 1;
                while (self->unk1d4 >= 5) {
                    self->unk1d4--;
                    self->unk1ec++;
                }
            }
            if (repeated & 0x20) {
                self->unk1d4--;
                if (self->unk1d4 < 0) {
                    if (self->unk1ec > 0) {
                        self->unk1ec--;
                        self->unk1d4 = 0;
                        scrolled = 1;
                    } else if (self->unk208 == 0) {
                        self->unk1d4 = self->unk1a4 - 1;
                    } else {
                        self->unk1ec = self->unk1a4 - 5;
                        self->unk1d4 = 4;
                        scrolled = 1;
                    }
                }
            } else if (repeated & 0x10) {
                self->unk1d4++;
                if (self->unk208 != 0) {
                    if (self->unk1d4 >= 5) {
                        if (self->unk1ec < self->unk1a4 - 5) {
                            self->unk1ec++;
                            self->unk1d4 = 4;
                        } else {
                            self->unk1ec = 0;
                            self->unk1d4 = 0;
                        }
                        scrolled = 1;
                    }
                } else if (self->unk1d4 >= self->unk1a4) {
                    self->unk1d4 = 0;
                }
            }
            changed = 1;
            if (self->unk208 != 0) {
                bar->unk4 = self->unk1ec;
                bar->unk10 = self->unk1d4;
            }
        }
    }
    if (self->unk1fc > 0) {
        self->unk1fc--;
    }
    if (scrolled) {
        for (i = 0; i < 5; i++) {
            ScriptObject_SetValue(Script_FindObject(self->script, 5, i), 0, 0x81);
            sprintf(self->unk14[i], data_ov005_021c05e8, data_ov005_021c0468[self->unkb4[self->unk1ec + i]]);
        }
        func_ov005_021bba00(self);
    }
    if (changed && (self->unk208 == 0 || bar->unk40 == 0)) {
        Sound_PlayEffect(0x38, -1, 0, 1);
    }
    if (changed) {
        int index = self->unk1ec + self->unk1d4;
        Unk021c0b60 *list = &data_ov005_021c0b60;

        if (index != list->unk370.unk0) {
            list->unk374 = list->unk370;
            list->unk370.unk0 = index;
            list->unk384 = 1;
        }
        sprintf(data_ov005_021c0dec, data_ov005_021c0608, &data_ov005_021c0b6c[index][8]);
        data_ov005_021c0b60.unk378 = self->unk104[index];
        func_ov005_021bfd3c(&data_ov005_021c0ef4, self->unk154[index]);
    }

    {
        void *object = Script_FindObject(self->script, 5, 15);
        int flags = 0;

        if (self->unk1d4 >= 0 && self->unk1d4 < 5 && self->unk1d4 >= 0 && self->unk1d4 < (self->unk1a4 >= 5 ? 5 : self->unk1a4)) {
            flags |= 0x51;
        }
        ScriptObject_SetValue(object, 3, self->unk1d4 * 0x30 + 0xd);
        ScriptObject_SetValue(object, 12, 0);
        ScriptObject_SetValue(object, 13, self->unk1d8 == 0 ? 0x24 : 0x23);
        ScriptObject_SetValue(object, 0, flags);
    }
    {
        int flags;
        void *object = Script_FindObject(self->script, 5, 0x17);

        flags = 0x41;
        if (confirm) {
            flags |= 2;
        }
        ScriptObject_SetValue(object, 12, 0);
        ScriptObject_SetValue(object, 13, self->unk1d8 == 1 ? 12 : 11);
        ScriptObject_SetValue(object, 0, flags);
    }
    {
        int flags;
        void *object = Script_FindObject(self->script, 5, 0x18);

        flags = 0x41;
        if (cancel) {
            flags |= 2;
        }
        ScriptObject_SetValue(object, 12, 0);
        ScriptObject_SetValue(object, 13, self->unk1d8 == 2 ? 1 : 0);
        ScriptObject_SetValue(object, 0, flags);
    }
    if (self->unk208 != 0) {
        {
            int active = bar->unk40 == 2;
            void *object = Script_FindObject(self->script, 5, 0x1a);
            int flags = 1;

            if (active) {
                flags |= 2;
            }
            ScriptObject_SetValue(object, 0, flags);
        }
        {
            int active = bar->unk40 == 3;
            void *object = Script_FindObject(self->script, 5, 0x1b);
            int flags = 1;

            if (active) {
                flags |= 2;
            }
            ScriptObject_SetValue(object, 0, flags);
        }
        {
            int active = bar->unk40 == 1;
            int flags;
            void *object = Script_FindObject(self->script, 5, 0x1c);

            flags = 0x11;
            if (active) {
                flags |= 2;
            }
            ScriptObject_SetValue(object, 3, self->unk1ec * 0xa8 / (self->unk1a4 - 5) + 0x16);
            ScriptObject_SetValue(object, 0, flags);
        }
    }
    if (self->unkc == 3) {
        func_ov005_021bbed0(self, 1);
    }
    return 1;
}
