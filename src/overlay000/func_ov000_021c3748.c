typedef struct {
    int unk0;
    char pad4[0x10];
} Entry;

typedef struct {
    Entry *unk0;
    int unk4;
    int unk8;
} Script;

extern Script data_ov000_0225d1d4;

int func_ov000_021c3748(void) {
    Script *script = &data_ov000_0225d1d4;

    if (script->unk0 != 0) {
        return script->unk0[script->unk8].unk0 == 0;
    } else {
        return 1;
    }
}
