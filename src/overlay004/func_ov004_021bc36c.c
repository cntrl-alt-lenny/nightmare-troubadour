typedef short s16;
typedef unsigned int u32;

typedef struct Script Script;

typedef struct {
    s16 unk0;
    s16 unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Entry_021be730;

typedef struct {
    Script *script;
    char pad4[8];
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    char pad1C[8];
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    char pad34[4];
    int unk38[8];
    int unk58;
} Unk021bc36c;

typedef struct {
    char pad0[0x5fc];
    u32 unk5FC;
    char pad600[0x660];
    int unkC60;
} Struct_02096fa8;

typedef struct {
    char pad0[0xc];
    int unkc;
} Unk021b7a04;

typedef struct {
    Script *script;
    char pad4[8];
    int unkC;
} Unk021bd990;

extern Entry_021be730 data_ov004_021be730[][5];
extern Struct_02096fa8 data_02096fa8;
extern Unk021b7a04 data_ov004_021bedd4;
extern Unk021bd990 data_ov004_021beda4;

extern int Script_GetSharedValue(int index);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_02018ce0(void);
extern int func_020278f4(int code);
extern u32 Card_GetPack(int id);
extern int func_020274a4(int id);
extern int func_ov004_021bdb38(Unk021b7a04 *self, int value);
extern int func_020202fc(int index, int value);
extern void *Script_FindObject(Script *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern int func_ov004_021bd990(Unk021bd990 *self, int index);

int func_ov004_021bc36c(Unk021bc36c *self) {
    int i;
    int flags;
    int j;
    int mask = 0;
    int code = 0;
    int scale = 1;
    Entry_021be730 *entry;

    for (i = 7; i >= 0; i--) {
        code += scale * self->unk38[i];
        mask |= 1 << i;
        scale *= 10;
    }
    entry = &data_ov004_021be730[self->unk18][self->unk14];
    if (entry->unk10 == 10) {
        if (mask == Script_GetSharedValue(2)) {
            int row;

            Sound_PlayEffect(0x3a, -1, 0, 1);
            flags = Script_GetSharedValue(0) | 1;
            if (code == 57300000 && func_02018ce0() == 10) {
                flags |= 0x302;
                self->unk30 = 1;
                self->unkC = 2;
            } else if (code == 375 && func_02018ce0() == 10) {
                flags |= 0x502;
                self->unkC = 3;
            } else {
                int enough = data_02096fa8.unk5FC >= 1000;
                int id = func_020278f4(code);
                int available;
                int owned;

                if (id >= 0) {
                    int pack = Card_GetPack(id);

                    available = pack >= 0 && ((1 << (pack - 1)) & data_02096fa8.unkC60);
                    owned = func_020274a4(id) != 0;
                } else {
                    available = 0;
                    owned = 0;
                }
                if (!enough) {
                    flags |= 8;
                } else if (id >= 0 && available) {
                    if (owned) {
                        flags |= 4;
                    } else {
                        flags |= 2;
                        func_ov004_021bdb38(&data_ov004_021bedd4, id);
                        self->unkC = 1;
                        self->unk10 = id;
                    }
                }
            }
            func_020202fc(0, flags);
            self->unk28 = 1;
            ScriptObject_SetValue(Script_FindObject(self->script, 5, 1), 0, 0);
            for (row = 0; row < 4; row++) {
                for (j = 0; j < 5; j++) {
                    if (data_ov004_021be730[row][j].unk4 >= 0) {
                        ScriptObject_SetValue(
                            Script_FindObject(self->script, 5, data_ov004_021be730[row][j].unk4 + 2), 0, 0);
                    }
                }
            }
        } else {
            self->unk2C = 1;
            Sound_PlayEffect(0x42, -1, 0, 1);
            func_020202fc(0, Script_GetSharedValue(0) | 0x2000);
        }
    } else if (entry->unk10 == 11) {
        Sound_PlayEffect(0x4a, -1, 0, 1);
        self->unk58--;
        if (self->unk58 < 0) {
            self->unk58 = 0;
        }
    } else if (entry->unk10 == 12) {
        Sound_PlayEffect(0x4a, -1, 0, 1);
        self->unk58++;
        if (self->unk58 >= 8) {
            self->unk58 = 7;
        }
    } else if (entry->unk10 >= 0) {
        Sound_PlayEffect(0x4a, -1, 0, 1);
        self->unk38[self->unk58] = entry->unk10;
        func_020202fc(self->unk58 + 3, entry->unk10);
        func_020202fc(2, Script_GetSharedValue(2) | (1 << self->unk58));
        self->unk58++;
        if (self->unk58 >= 8) {
            self->unk58 = 7;
        }
        if (mask == Script_GetSharedValue(2)) {
            void *object;

            self->unk24 = 1;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 5; j++) {
                    Entry_021be730 *other = &data_ov004_021be730[i][j];

                    if (other->unk4 >= 0 && other->unk10 == 10) {
                        object = Script_FindObject(self->script, 5, other->unk4 + 2);
                        flags = ScriptObject_GetValueThunk(object, 0) | 4;
                        ScriptObject_SetValue(object, 12, 12);
                        ScriptObject_SetValue(object, 0, flags);
                    }
                }
            }
        }
    }
    if (entry->unk4 >= 0) {
        void *object = Script_FindObject(self->script, 5, entry->unk4 + 2);

        flags = ScriptObject_GetValueThunk(object, 0) | 8;
        ScriptObject_SetValue(object, 0, flags);
    }
    func_ov004_021bd990(&data_ov004_021beda4, self->unk58);
    return 1;
}
