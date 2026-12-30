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

extern Script data_ov000_0225d1d4;

int func_ov000_021c3ce0(Entry *entry, int op1, int op2, int backward) {
    Script *script = &data_ov000_0225d1d4;
    int i = 0;
    int current;

    if (op2 != 0) {
        switch (backward) {
        case 0:
            for (; op1 != entry[i].unk0 && op2 != entry[i].unk0 && entry[i].unk0 != 0; i++) {
            }
            if (entry[i].unk0 != 0) {
                return i;
            }
            break;
        case 1:
            current = script->unk8;
            for (; op1 != entry[i].unk0 && op2 != entry[i].unk0 && current + i >= 0; i--) {
            }
            if (i + current >= 0) {
                return i;
            }
            break;
        }
    } else {
        switch (backward) {
        case 0:
            for (; op1 != entry[i].unk0 && entry[i].unk0 != 0; i++) {
            }
            if (entry[i].unk0 != 0) {
                return i;
            }
            break;
        case 1:
            current = script->unk8;
            for (; op1 != entry[i].unk0 && current + i >= 0; i--) {
            }
            if (i + current >= 0) {
                return i;
            }
            break;
        }
    }
    return 0;
}
