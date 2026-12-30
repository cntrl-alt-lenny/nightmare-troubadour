typedef unsigned short u16;

typedef struct Script Script;
struct SoundEntry;

typedef struct {
    Script *script;
    Script *unk4;
    char pad8[4];
    int unkc;
    char pad10[0xc];
    int unk1c;
    int unk20;
    int unk24;
    char pad28[4];
    int unk2c;
    int unk30;
    char pad34[0x10];
    int unk44;
    char pad48[0x268];
    int *unk2b0;
    int unk2b4;
    int unk2b8;
    char pad2bc[0x40];
    char unk2fc[0x48][0x20];
} UnkStruct;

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

typedef struct {
    char pad0[0x1c];
    int unk1c;
} Struct_02094160;

/* Is there an entry at this column and line of the list? */
#define HAS_ENTRY(self, column, line) \
    ((column) >= 0 && (column) < 12 && (line) * 12 + (column) < (self)->unk2b4)

extern Unk02094c60 data_02094c60;
extern ScrollBar data_ov003_021bb310;
extern char data_ov010_021c0870[];
extern char data_ov010_021c0844[];
extern char data_ov010_021bfb90[];
extern Struct_02094160 gSharedState;

extern int func_ov003_021b805c(ScrollBar *bar);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern char *func_ov010_021bf298(void *self);
extern int func_ov010_021bf2ac(void *arg0, int arg1);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern char *func_ov010_021beb18(void *self);
extern char *func_ov010_021beafc(void *self);
extern int func_ov010_021beb04(void *self, int value);
extern int func_020274c8(int arg0);
extern int func_ov010_021bf268(void *self, int value);
extern int func_ov010_021bf35c(void *self, int value);
extern int func_02027480(int arg0);
extern int func_ov010_021beb20(void *self, int value);
extern int func_020274a4(int id);
extern int func_ov010_021bc00c(UnkStruct *arg0, int arg1);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_ov010_021bb7cc(UnkStruct *arg0);

int func_ov010_021bc5b4(UnkStruct *self) {
    int x;
    int y;
    int scrolled;
    int redraw;
    int cancel;
    ScrollBar *bar;
    int locked;
    void *detail;
    int pressed;
    int repeated;
    int changed;
    int delta;
    void *picture;

    if (self->unk2c > 0) {
        self->unk2c--;
        if (self->unk44 != 0) {
            func_ov003_021b805c(&data_ov003_021bb310);
        }
        return 1;
    }

    changed = 0;
    scrolled = 0;
    redraw = 0;
    cancel = 0;
    delta = 0;
    pressed = data_02094c60.unk44;
    repeated = data_02094c60.unk46;
    bar = &data_ov003_021bb310;
    detail = data_ov010_021c0870;
    picture = data_ov010_021c0844;
    if (self->unk44 != 0 && bar->unk40 != 0) {
        locked = 1;
    } else {
        locked = 0;
    }

    if (Touch_IsHeld() || func_02006590()) {
        Touch_GetPoint(&x, &y);
        if (self->unk44 != 0) {
            int oldScroll = self->unk24;
            int oldCursor = self->unk20;
            int oldState = bar->unk40;
            int moved;
            int state;

            func_ov003_021b805c(bar);
            delta = bar->unk4 - oldScroll;
            moved = bar->unk10 - oldCursor;
            state = bar->unk40;
            if (delta != 0) {
                scrolled = 1;
            }
            if (moved != 0) {
                changed = 1;
                self->unk20 += moved;
            }
            if (state != 0 || (oldState != 0 && state == 0)) {
                if (delta != 0) {
                    redraw = 1;
                }
            }
        }
        if ((self->unk44 == 0 || bar->unk40 == 0) && redraw == 0) {
            int column = (x + 10) / 19 - 1;
            int row = (y - 3) / 30 - 1;

            if (column >= 0 && column < 12 && row >= 0 && row < 5 && HAS_ENTRY(self, column, self->unk24 + row)) {
                if (column != self->unk1c || row != self->unk20) {
                    self->unk1c = column;
                    self->unk20 = row;
                    changed = 1;
                }
                if (self->unk44 != 0) {
                    bar->unk10 = self->unk20;
                }
            }
            if (x >= 0xe0 && x < 0xf8 && y >= 4 && y < 0x1c) {
                cancel = 1;
                if (func_02006590()) {
                    self->unkc = 1;
                    self->unk30 = 1;
                }
            }
        }
    } else if ((pressed & 1) && !locked) {
        self->unkc = 0;
        cancel = 1;
        self->unk30 = 1;
    } else if ((pressed & 2) && !locked) {
        self->unkc = 1;
        cancel = 1;
        self->unk30 = 1;
    } else if ((pressed & 0x400) && !locked) {
        func_ov010_021bf2ac(detail, func_ov010_021bf298(detail) == 0 ? 1 : 0);
        Sound_PlayEffect(0x4a, -1, 0, 1);
    } else if ((pressed & 0x800) && !locked) {
        if (func_ov010_021beb18(picture) != 0) {
            func_ov010_021beb04(picture, func_ov010_021beafc(picture) == 0 ? 1 : 0);
        }
    } else if ((repeated & 0xf0) && self->unk2b4 > 0 && !locked) {
        if (self->unk20 < 0) {
            scrolled = 1;
            redraw = 1;
            while (self->unk20 < 0) {
                self->unk20++;
                self->unk24--;
            }
        }
        if (self->unk20 >= 5) {
            scrolled = 1;
            redraw = 1;
            while (self->unk20 >= 5) {
                self->unk20--;
                self->unk24++;
            }
        }
        if (repeated & 0x20) {
            do {
                self->unk1c--;
                if (self->unk1c < 0) {
                    self->unk1c = 11;
                }
            } while (!HAS_ENTRY(self, self->unk1c, self->unk24 + self->unk20));
        } else if (repeated & 0x10) {
            do {
                self->unk1c++;
                if (self->unk1c >= 12) {
                    self->unk1c = 0;
                }
            } while (!HAS_ENTRY(self, self->unk1c, self->unk24 + self->unk20));
        } else if (repeated & 0x40) {
            if (self->unk44 != 0) {
                self->unk20--;
                if (self->unk20 < 0) {
                    self->unk20 = 0;
                    if (self->unk44 != 0 && self->unk24 > 0) {
                        delta = -1;
                        scrolled = 1;
                    }
                }
            } else {
                do {
                    self->unk20--;
                    if (self->unk20 < 0) {
                        self->unk20 = 4;
                    }
                } while (!HAS_ENTRY(self, self->unk1c, self->unk20));
            }
        } else if (repeated & 0x80) {
            if (self->unk44 != 0) {
                int rows;

                self->unk20++;
                rows = self->unk2b8 >= 5 ? 5 : self->unk2b8;
                if (self->unk20 >= rows) {
                    self->unk20 = rows - 1;
                    if (self->unk44 != 0 && self->unk24 < self->unk2b8 - 5) {
                        delta = 1;
                        scrolled = 1;
                    }
                }
                if (!HAS_ENTRY(self, self->unk1c, self->unk20 + (self->unk24 + delta))) {
                    self->unk20--;
                }
            } else {
                do {
                    self->unk20++;
                    if (self->unk20 >= 5) {
                        self->unk20 = 0;
                    }
                } while (!HAS_ENTRY(self, self->unk1c, self->unk20));
            }
        }
        changed = 1;
        if (self->unk44 != 0) {
            bar->unk4 = self->unk24 + delta;
            bar->unk10 = self->unk20;
        }
    }

    if (changed && (self->unk44 == 0 || bar->unk40 == 0)) {
        Sound_PlayEffect(0x38, -1, 0, 1);
    }
    if (changed) {
        int index = (self->unk20 + (self->unk24 + delta)) * 12 + self->unk1c;
        unsigned int card;
        int shown;

        if (index < self->unk2b4) {
            shown = self->unk2b0[index];
        } else {
            shown = 0;
        }
        card = shown;
        func_ov010_021bf268(detail, func_020274c8(shown) == 0 ? 1 : 0);
        func_ov010_021bf35c(detail, shown);
        if (!func_020274c8(card) || !func_02027480(card)) {
            shown = 0;
        }
        func_ov010_021beb20(picture, shown);
        func_ov010_021bc00c(self, func_020274a4(card) ? 1 : 0);
    }

    if (redraw) {
        int value;
        int row;

        for (row = 0; row < 6; row++) {
            int column;

            for (column = 0; column < 12; column++) {
                int index = row * 12 + column;
                int top = self->unk24 + delta;
                int above = top > 1 ? top - 1 : 0;
                int entry = ((above + (5 - row)) / 6 * 6 + row) * 12 + column;
                void *object;
                char *text;

                value = 0;
                if (entry < self->unk2b4) {
                    value |= 0x521;
                }
                object = Script_FindObject(self->unk4, 5, index + 1);
                ScriptObject_SetValue(object, 3, column * 0x13 + 0x12);
                ScriptObject_SetValue(object, 4, (row - top % 6 + 6) % 6 * 0x1e + 0x30);
                ScriptObject_SetValue(object, 0x11, 3);
                ScriptObject_SetValue(object, 0x12, 1);
                ScriptObject_SetValue(object, 0, value);
                text = self->unk2fc[index];
                sprintf(text, data_ov010_021bfb90,
                        entry < self->unk2b4 && func_020274c8(self->unk2b0[entry]) ? self->unk2b0[entry] : 0);
            }
        }
    } else if (scrolled) {
        int hidden = (self->unk24 + 5) % 6;
        int row;

        for (row = 0; row < 6; row++) {
            int entry;
            int column;
            int spriteX;

            for (column = 0, spriteX = 0x12; column < 12; spriteX += 0x13, column++) {
                int fromX;
                int fromY;
                int value;
                void *object = Script_FindObject(self->unk4, 5, row * 12 + column + 1);

                value = ScriptObject_GetValueThunk(object, 0) | 0x40;
                if (row == hidden) {
                    value |= 0x520;
                }
                if (row == hidden) {
                    char *text;

                    entry = (self->unk24 + (delta > 0 ? 5 : -1)) * 12 + column;
                    fromX = spriteX;
                    fromY = (delta > 0 ? 5 : -1) * 0x1e + 0x30;
                    ScriptObject_SetValue(object, 3, fromX);
                    ScriptObject_SetValue(object, 4, fromY);
                    text = self->unk2fc[row * 12 + column];
                    sprintf(text, data_ov010_021bfb90,
                            entry < self->unk2b4 && func_020274c8(self->unk2b0[entry]) ? self->unk2b0[entry] : 0);
                    if (entry < self->unk2b4) {
                        value |= 1;
                    } else {
                        value = 0;
                    }
                } else {
                    fromX = ScriptObject_GetValueThunk(object, 3);
                    fromY = ScriptObject_GetValueThunk(object, 4);
                }
                ScriptObject_SetValue(object, 6, fromX);
                ScriptObject_SetValue(object, 7, fromY + (delta < 0 ? 0x1e : -0x1e));
                ScriptObject_SetValue(object, 0x11, 3);
                ScriptObject_SetValue(object, 0x12, 1);
                ScriptObject_SetValue(object, 0, value);
            }
        }
    }

    {
        int value;
        void *object = Script_FindObject(self->script, 5, 3);

        value = ScriptObject_GetValueThunk(object, 0) | 0x200;
        if (cancel) {
            value |= 2;
        }
        ScriptObject_SetValue(object, 0xd, cancel ? 5 : 4);
        ScriptObject_SetValue(object, 0, value);
    }
    if (self->unk44 != 0) {
        {
            int active = bar->unk40 == 2;
            void *object = Script_FindObject(self->script, 5, 6);
            int value = ScriptObject_GetValueThunk(object, 0);

            if (active) {
                value |= 2;
            }
            ScriptObject_SetValue(object, 0, value);
        }
        {
            int active = bar->unk40 == 3;
            void *object = Script_FindObject(self->script, 5, 7);
            int value = ScriptObject_GetValueThunk(object, 0);

            if (active) {
                value |= 2;
            }
            ScriptObject_SetValue(object, 0, value);
        }
        {
            int active = bar->unk40 == 1;
            int value;
            void *object = Script_FindObject(self->script, 5, 8);

            value = ScriptObject_GetValueThunk(object, 0) | 0x200;
            if (active) {
                value |= 2;
            }
            ScriptObject_SetValue(object, 0xd, active ? 3 : 1);
            ScriptObject_SetValue(object, 0, value);
        }
    }
    if (scrolled) {
        self->unk24 += delta;
        func_ov010_021bb7cc(self);
        if (!redraw) {
            self->unk2c = 5;
        }
        gSharedState.unk1c = 1;
    }
    return 1;
}
