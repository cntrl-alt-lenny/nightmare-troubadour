typedef struct {
    int unk0;
} Ov000Work;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} Entry;

typedef struct {
    Entry *unk0;
    int unk4;
    int unk8;
} Script;

extern Ov000Work data_ov000_0225d090;
extern Script data_ov000_0225d1d4;

extern void func_ov015_02265824(void);

int func_ov000_021c2424(void) {
    Script *script = &data_ov000_0225d1d4;

    if (data_ov000_0225d090.unk0) {
        return 1;
    }
    switch (script->unk4) {
    case 0:
        func_ov015_02265824();
        script->unk4++;
        break;
    case 1:
        return 1;
    }
    return 0;
}
