typedef struct {
    int unk0;
    int unk4[4];
} Entry;

int func_ov000_021c19c0(int *args, int arg1, int arg2, int arg3) {
    Entry *entries = (Entry *)args;
    int i = 0;
    Entry *entry;

    if (arg2 != 0) {
        switch (arg3) {
        case 0:
            for (; arg1 != (entry = &entries[i])->unk0 && arg2 != entry->unk0 && entry->unk0 != 0; i++) {
                if (entry->unk0 == 2) {
                    i += func_ov000_021c19c0(&entry[1].unk0, 4, 0, 0) + 1;
                }
            }
            if (entry->unk0 != 0) {
                return i;
            }
            break;
        case 1:
            break;
        }
    } else {
        switch (arg3) {
        case 0:
            for (; arg1 != (entry = &entries[i])->unk0 && entry->unk0 != 0; i++) {
                if (entry->unk0 == 2) {
                    i += func_ov000_021c19c0(&entry[1].unk0, 4, 0, 0) + 1;
                }
            }
            if (entry->unk0 != 0) {
                return i;
            }
            break;
        case 1:
            break;
        }
    }
    return 0;
}
