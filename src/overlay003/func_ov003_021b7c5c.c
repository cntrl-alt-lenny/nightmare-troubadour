typedef struct Script Script;

typedef struct {
    short id;
    short unk2;
    short unk4;
    char pad6[0xc];
    short unk12;
    char pad14[2];
    unsigned short unk16;
} Unk_0206c0e0;

typedef struct {
    Script *unk0;
    Script *unk4;
    int unk8;
    char padC[0x50];
    int unk5C;
    int unk60;
    int unk64;
    char pad68[0xc];
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    char pad90[0x44];
    int unkD4;
    int unkD8;
    char padDC[4];
} UnkStruct;

extern Unk_0206c0e0 data_0206c0e0[];
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int func_02027238(int cardId);

int func_ov003_021b7c5c(UnkStruct *self) {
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
    ScriptObject_SetValue(object, 0xb, self->unkD8);
    ScriptObject_SetValue(object, 0, flags);
    ScriptObject_SetValue(Script_FindObject(self->unk4, 3, 1), 0xb, self->unkD8);

    if (self->unk74 != 0 && self->unk0 != 0) {
        Unk_0206c0e0 *entry;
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
