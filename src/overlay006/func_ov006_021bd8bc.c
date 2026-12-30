#include "game/main_shared.h"
#include "game/script_player.h"

typedef enum { MODE_0, MODE_1 } Mode;
typedef struct SoundEntry SoundEntry;
typedef struct Ov006NodeEntry Ov006NodeEntry;

typedef struct Ov006_021bb7dc {
    Script *script;
    u8 pad4[4];
    int unk8;
    u8 padC[0x10];
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    u8 pad44[8];
    int unk4C;
    Mode unk50;
    u8 pad54[0x18];
    Ov006NodeEntry *unk6C;
    int unk70;
    int unk74;
} Ov006_021bb7dc;

typedef Ov006_021bb7dc Ov006_021bc9d8;
typedef Ov006_021bb7dc UnkStruct;
typedef Ov006_021bb7dc Menu;

typedef struct ScrollBar {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    u8 pad14[0x2c];
    int unk40;
} ScrollBar;

extern ScrollBar data_ov003_021bb310;
extern u32 Touch_IsHeld(void);
extern u32 func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern int func_ov003_021b805c(ScrollBar *bar);
extern int func_02006498(void);
extern int func_ov006_021bd510(Ov006_021bb7dc *self);
extern u32 Touch_IsPressed(void);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern int func_ov006_021bcac0(Ov006_021bc9d8 *self);
extern int func_ov006_021bb794(UnkStruct *self);
extern int func_ov006_021bd43c(Ov006_021bb7dc *self, int arg1);
extern int func_ov006_021bb9bc(Ov006_021bb7dc *self);
extern int func_ov006_021bc138(Menu *self);
extern int func_ov006_021bba3c(UnkStruct *self);
extern int func_ov006_021bb7dc(Ov006_021bb7dc *self);

int func_ov006_021bd8bc(Ov006_021bb7dc *self) {
    u16 keys;
    int position;
    int busy;
    ScrollBar *bar;
    u16 repeat;
    int tabChanged;
    int moved;
    int changed;
    int scrolled;
    int confirm;
    int cancel;
    int cursor;

    if (self->unk3C > 0) {
        self->unk3C--;
        return 1;
    }

    tabChanged = 0;
    moved = 0;
    changed = 0;
    scrolled = 0;
    confirm = 0;
    cancel = 0;
    keys = data_02094c60.unk44;
    repeat = data_02094c60.unk46;
    bar = &data_ov003_021bb310;
    if (self->unk24 == 0) {
        cursor = self->unk28;
        position = self->unk30;
    } else {
        cursor = self->unk2C;
        position = self->unk34;
    }
    if (self->unk4C && bar->unk40) {
        busy = 1;
    } else {
        busy = 0;
    }

    if (Touch_IsHeld() || func_02006590()) {
        int x, y;

        Touch_GetPoint(&x, &y);
        if (self->unk4C) {
            int oldPosition = position;
            int oldCursor = cursor;

            func_ov003_021b805c(bar);
            position = bar->unk4;
            cursor = bar->unk10;
            if (position != oldPosition) {
                scrolled = 1;
            }
            if (cursor != oldCursor) {
                moved = 1;
            }
            if (self->unk24 == 0) {
                self->unk28 = cursor;
                self->unk30 = position;
            } else {
                self->unk2C = cursor;
                self->unk34 = position;
            }
        }
        if (!self->unk4C || !bar->unk40) {
            int column = (x + 190) / 208 - 1;
            int row = (y - 32) / 16 - 1;

            if (column == 0 && row >= 0 && row >= 0 &&
                row < (self->unk70 - 1 < 8 ? self->unk70 - 1 : 8)) {
                if (row != cursor) {
                    moved = 1;
                    cursor = row;
                }
                if (self->unk4C) {
                    bar->unk10 = cursor;
                }
                if ((func_02006590() && x - 18 < 32) ||
                    (func_02006498() && row == self->unk38)) {
                    if (self->unk24 == 0) {
                        self->unk28 = cursor;
                        self->unk30 = position;
                    } else {
                        self->unk2C = cursor;
                        self->unk34 = position;
                    }
                    changed = func_ov006_021bd510(self);
                }
                if (Touch_IsPressed()) {
                    self->unk38 = row;
                }
            } else if (Touch_IsPressed()) {
                self->unk38 = -1;
            }

            if (x >= 4 && x < 96 && y >= 25 && y < 41) {
                if (self->unk24 != 0 && func_02006590()) {
                    self->unk24 = 0;
                    tabChanged = 1;
                }
            } else if (x >= 96 && x < 184 && y >= 25 && y < 41) {
                if (self->unk24 == 0 && func_02006590()) {
                    tabChanged = 1;
                    self->unk24 = 1;
                }
            }
            if (x >= 192 && x < 216 && y >= 8 && y < 32) {
                confirm = 1;
                if (func_02006590()) {
                    if (cursor < 0) {
                        moved = 1;
                        scrolled = 1;
                        while (cursor < 0) {
                            cursor++;
                            position--;
                        }
                    }
                    if (cursor >= 8) {
                        moved = 1;
                        scrolled = 1;
                        while (cursor >= 8) {
                            cursor--;
                            position++;
                        }
                    }
                    if (self->unk24 == 0) {
                        self->unk28 = cursor;
                        self->unk30 = position;
                    } else {
                        self->unk2C = cursor;
                        self->unk34 = position;
                    }
                    changed = func_ov006_021bd510(self);
                }
            }
            if (x >= 224 && x < 248 && y >= 8 && y < 32) {
                cancel = 1;
                if (func_02006590()) {
                    self->unk8 = 1;
                    self->unk40 = 1;
                }
            }
        }
    } else if ((keys & 1) && !busy) {
        confirm = 1;
        if (cursor < 0) {
            moved = 1;
            scrolled = 1;
            while (cursor < 0) {
                cursor++;
                position--;
            }
        }
        if (cursor >= 8) {
            moved = 1;
            scrolled = 1;
            while (cursor >= 8) {
                cursor--;
                position++;
            }
        }
        if (self->unk24 == 0) {
            self->unk28 = cursor;
            self->unk30 = position;
        } else {
            self->unk2C = cursor;
            self->unk34 = position;
        }
        changed = func_ov006_021bd510(self);
    } else if ((keys & 2) && !busy) {
        self->unk8 = 1;
        cancel = 1;
        self->unk40 = 1;
    } else if ((keys & 0x400) && !busy) {
        tabChanged = 1;
        self->unk24 = 1 - self->unk24;
    } else if ((keys & 8) && !busy) {
    } else if ((repeat & 0xf0) && !busy) {
        if (cursor < 0) {
            scrolled = 1;
            while (cursor < 0) {
                cursor++;
                position--;
            }
        }
        if (cursor >= 8) {
            scrolled = 1;
            while (cursor >= 8) {
                cursor--;
                position++;
            }
        }
        if (repeat & 0x20) {
            if (self->unk4C && position > 0) {
                position -= 8;
                if (position < 0) {
                    position = 0;
                }
                scrolled = 1;
            } else {
                cursor = 0;
            }
        } else if (repeat & 0x10) {
            if (self->unk4C && position < self->unk70 - 9) {
                position += 8;
                if (self->unk70 - 9 <= position) {
                    position = self->unk70 - 9;
                }
                scrolled = 1;
            } else {
                cursor = (self->unk70 - 1 < 8 ? self->unk70 - 1 : 8) - 1;
            }
        } else if (repeat & 0x40) {
            if (--cursor < 0) {
                cursor = 0;
                if (self->unk4C && position > 0) {
                    position--;
                    scrolled = 1;
                }
            }
        } else if (repeat & 0x80) {
            int count = self->unk70 - 1 < 8 ? self->unk70 - 1 : 8;

            if (++cursor >= count) {
                cursor = count - 1;
                if (self->unk4C && position < self->unk70 - 9) {
                    position++;
                    scrolled = 1;
                }
            }
        }
        moved = 1;
        if (self->unk4C) {
            bar->unk4 = position;
            bar->unk10 = cursor;
        }
    }

    if (!tabChanged && !changed) {
        if (self->unk24 == 0) {
            self->unk28 = cursor;
            self->unk30 = position;
        } else {
            self->unk2C = cursor;
            self->unk34 = position;
        }
        if (self->unk4C) {
            bar->unk4 = position;
            bar->unk10 = cursor;
        }
    }
    if (tabChanged) {
        Sound_PlayEffect(0x60, -1, 0, 1);
        self->unk50 = self->unk24 == 0 ? MODE_0 : MODE_1;
        func_ov006_021bcac0(self);
        func_ov006_021bb794(self);
        func_ov006_021bd43c(self, 0);
    }
    if (moved && (!self->unk4C || !bar->unk40)) {
        Sound_PlayEffect(0x38, -1, 0, 1);
    }
    if (moved || tabChanged) {
        func_ov006_021bb9bc(self);
    }
    if (scrolled || tabChanged) {
        if (self->unk24 == 0) {
            func_ov006_021bc138(self);
        } else {
            func_ov006_021bba3c(self);
        }
        func_ov006_021bb7dc(self);
    }

    {
        void *object = Script_FindObject(self->script, 5, 0x18);
        int flags = ScriptObject_GetValueThunk(object, 0) | 0x80;
    
        if (confirm) {
            flags |= 0x10;
        }
        ScriptObject_SetValue(object, 0xc, 0);
        ScriptObject_SetValue(object, 0xd, confirm ? 0x23 : 0x22);
        ScriptObject_SetValue(object, 0, flags);
    }
    {
        void *object = Script_FindObject(self->script, 5, 0x19);
        int flags = ScriptObject_GetValueThunk(object, 0) | 0x80;
    
        if (cancel) {
            flags |= 0x10;
        }
        ScriptObject_SetValue(object, 0xc, 0);
        ScriptObject_SetValue(object, 0xd, cancel ? 0x21 : 0x20);
        ScriptObject_SetValue(object, 0, flags);
    }
    if (self->unk4C) {
        {
            int pressed = bar->unk40 == 2;
            void *object = Script_FindObject(self->script, 5, 0x1a);
            int flags = ScriptObject_GetValueThunk(object, 0);
        
            if (pressed) {
                flags |= 0x10;
            }
            ScriptObject_SetValue(object, 0, flags);
        }
        {
            int pressed = bar->unk40 == 3;
            void *object = Script_FindObject(self->script, 5, 0x1b);
            int flags = ScriptObject_GetValueThunk(object, 0);
        
            if (pressed) {
                flags |= 0x10;
            }
            ScriptObject_SetValue(object, 0, flags);
        }
        {
            int pressed = bar->unk40 == 1;
            void *object = Script_FindObject(self->script, 5, 0x1c);
            int flags = ScriptObject_GetValueThunk(object, 0) | 0x80;
        
            if (pressed) {
                flags |= 0x10;
            }
            ScriptObject_SetValue(object, 0xc, 0);
            ScriptObject_SetValue(object, 0xd, pressed ? 0x1f : 0x1d);
            ScriptObject_SetValue(object, 0, flags);
        }
    }
    return 1;
}
