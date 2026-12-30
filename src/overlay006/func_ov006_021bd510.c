#include "game/ov003_shared.h"
#include "game/ov006_shared.h"

typedef enum { OFF, ON } Toggle;
typedef enum { MODE_0, MODE_1 } Mode;
typedef struct SoundEntry SoundEntry;

extern Ov006_021bf234 data_ov006_021bf704[192];

extern int func_ov006_021bcac0(Ov006_021bb7dc *self);
extern int func_ov006_021bb9bc(Ov006_021bb7dc *self);
extern int func_ov006_021bc138(Ov006_021bb7dc *self);
extern int func_ov006_021bba3c(Ov006_021bb7dc *self);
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

        Toggle toggle = node->unk16_0 == 0 ? ON : OFF;
        node->flags = (node->flags & ~1) | (toggle & 1u);
        self->unk50 = self->unk24 == 0 ? MODE_0 : MODE_1;
        func_ov006_021bcac0(self);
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
            func_ov006_021bc138(self);
        } else {
            func_ov006_021bba3c(self);
        }
        func_ov006_021bb7dc(self);
        object = Script_FindObject(self->script, 5, cursor * 3);
        flags = ScriptObject_GetValueThunk(object, 0) | 0x400;
        ScriptObject_SetValue(object, 0, flags);
        Sound_PlayEffect(0x4a, -1, 0, 1);
        self->unk3C = 10;
    } else if (self->unk24 == 0) {
        Ov006_021bf234 *info = &data_ov006_021bf704[entry->node->id];

        data_ov006_021c03f4.unk4C = func_02026d90(info->unk8);
        data_ov006_021c03f4.unk50 = func_02026d68(info->unkc);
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
