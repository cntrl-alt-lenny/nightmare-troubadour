#include "game/types.h"
#include "game/ov003_shared.h"

typedef enum { OFF, ON } Toggle;
typedef enum { MODE_0, MODE_1 } Mode;

typedef struct SoundEntry SoundEntry;

typedef struct Item {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    int unk8;
    int unkC;
} Item;

typedef struct Ov006_021bd748 {
    struct Ov006_021bd748 *parent;
    struct Ov006_021bd748 *child;
    struct Ov006_021bd748 *prev;
    struct Ov006_021bd748 *next;
    Item *unk10;
    short id;
    union {
        u16 raw;
        struct {
            u16 unk16_0 : 1;
            u16 unk16_1 : 1;
        } bits;
    } unk16;
} Ov006_021bd748;

typedef struct Ov006NodeEntry {
    Ov006_021bd748 *node;
    int depth;
} Ov006NodeEntry;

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
    u8 pad38[4];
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
typedef Ov006_021bb7dc Menu;
typedef Ov006_021bb7dc UnkStruct;

typedef struct Ov006_021c03f4 {
    Script *script;
    u8 pad4[0x48];
    char *unk4C;
    char *unk50;
    int unk54;
} Ov006_021c03f4;

extern Item data_ov006_021bf704[192];
extern Ov006_021c03f4 data_ov006_021c03f4;
extern Ov003ScrollBar data_ov003_021bb310;

extern int func_ov006_021bcac0(Ov006_021bc9d8 *self);
extern int func_ov006_021bb9bc(Ov006_021bb7dc *self);
extern int func_ov006_021bc138(Menu *self);
extern int func_ov006_021bba3c(UnkStruct *self);
extern int func_ov006_021bb7dc(Ov006_021bb7dc *self);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);
extern char *func_02026d90(int id);
extern char *func_02026d68(int index);

int func_ov006_021bd510(Ov006_021bb7dc *self) {
    void *object;
    int cursor;
    int position;
    int moved;
    Ov006NodeEntry *entry;
    Ov003ScrollBar *bar;

    if (self->unk24 == 0) {
        position = self->unk30;
        cursor = self->unk28;
    } else {
        position = self->unk34;
        cursor = self->unk2C;
    }
    entry = &self->unk6C[position + 1 + cursor];
    moved = 0;
    if (entry->depth == 1 || (entry->depth == 2 && self->unk24 == 0)) {
        Ov006_021bd748 *node = entry->node;

        int flags;

        Toggle toggle = node->unk16.bits.unk16_0 == 0 ? ON : OFF;
        node->unk16.raw = (node->unk16.raw & ~1) | (toggle & 1u);
        self->unk50 = self->unk24 == 0 ? MODE_0 : MODE_1;
        func_ov006_021bcac0((Ov006_021bc9d8 *)self);
        if (self->unk4C != 0 && position > self->unk70 - 9) {
            int excess = position - (self->unk70 - 9);

            position -= excess;
            cursor += excess;
            moved = 1;
        } else if (self->unk4C == 0 && position > 0) {
            cursor += position;
            position = 0;
            moved = 1;
        }
        if (moved) {
            if (self->unk24 == 0) {
                self->unk28 = cursor;
                self->unk30 = position;
            } else {
                self->unk2C = cursor;
                self->unk34 = position;
            }
            func_ov006_021bb9bc(self);
        }
        if (self->unk24 == 0) {
            func_ov006_021bc138((Menu *)self);
        } else {
            func_ov006_021bba3c((UnkStruct *)self);
        }
        func_ov006_021bb7dc(self);
        object = Script_FindObject(self->script, 5, cursor * 3);
        flags = ScriptObject_GetValueThunk(object, 0) | 0x400;
        ScriptObject_SetValue(object, 0, flags);
        Sound_PlayEffect(0x4a, -1, 0, 1);
        self->unk3C = 10;
    } else if (self->unk24 == 0) {
        Item *info = &data_ov006_021bf704[entry->node->id];

        data_ov006_021c03f4.unk4C = func_02026d90(info->unk8);
        data_ov006_021c03f4.unk50 = func_02026d68(info->unkC);
        self->unk8 = 0;
        self->unk40 = 1;
    } else {
        self->unk1C = entry->node->id;
        self->unk20 = entry->node->unk10->unk0;
        self->unk8 = 0;
        self->unk40 = 1;
    }
    bar = &data_ov003_021bb310;
    if (self->unk24 == 0) {
        self->unk28 = cursor;
        self->unk30 = position;
    } else {
        self->unk2C = cursor;
        self->unk34 = position;
    }
    if (self->unk4C != 0) {
        bar->unk4 = position;
        bar->unk10 = cursor;
    }
    return moved;
}
