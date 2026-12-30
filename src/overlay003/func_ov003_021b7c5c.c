#include "game/main_shared.h"
#include "game/ov003_shared.h"
#include "game/script_player.h"

extern Main_0206c0e0 data_0206c0e0[];
extern int func_02027238(int cardId);

int func_ov003_021b7c5c(Ov003_021bb224 *self) {
    void *object;
    int flags;

    object = Script_FindObject(self->unk4, 3, 0);
    flags = 1;
    if (self->unk60 != 0) {
        flags |= 8;
    }
    if (self->unk64 != 0) {
        flags |= 0x10;
    }
    ScriptObject_SetValue(object, 0xb, self->unkd8);
    ScriptObject_SetValue(object, 0, flags);
    ScriptObject_SetValue(Script_FindObject(self->unk4, 3, 1), 0xb, self->unkd8);

    if (self->unk74 != 0 && self->unk0 != 0) {
        Main_0206c0e0 *entry;
        int found;
        int id;
        void *card;
        int cardFlags;

        card = Script_FindObject(self->unk0, 3, 1);
        entry = data_0206c0e0;
        found = 0;
        id = func_02027238(self->unk80);
        for (; entry->id >= 0; entry++) {
            if (entry->id == id) {
                found = 1;
                break;
            }
        }
        if (found) {
            ScriptObject_SetValue(card, 0xe, entry->unk2);
            ScriptObject_SetValue(card, 0xf, entry->unk4);
            ScriptObject_SetValue(card, 0xd, entry->unk16);
            ScriptObject_SetValue(card, 0xa, entry->unk12);
            cardFlags = 1;
            if (id != self->unk5C) {
                cardFlags |= 0x40;
            }
            if (self->unk7C != 0) {
                cardFlags |= 0x200;
                self->unk7C = 0;
            }
            if (self->unk78 != 0) {
                cardFlags |= 4;
            }
            self->unk5C = id;
        } else {
            self->unk5C = -1;
            cardFlags = 0;
        }
        ScriptObject_SetValue(card, 0, cardFlags);
    }
    self->unk8++;
    self->unkD4++;
    self->unk8C++;
    if (self->unk8C >= self->unk84 + 0x60) {
        self->unk8C = 0;
    }
    return 1;
}
