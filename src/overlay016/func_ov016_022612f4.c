typedef struct {
    char pad0[0x890];
    int unk890_0 : 8;
    int unk890_8 : 8;
    int unk890_16 : 8;
    int unk890_24 : 4;
    int unk890_28 : 4;
    char pad894[4];
    signed char unk898;
} Ov016Work;

typedef struct {
    int unk0[4];
} TextOffsets;

typedef struct {
    int unk0[3][6];
} TextTable;

extern Ov016Work data_ov016_02269080;
extern const TextOffsets data_ov016_022685fc;
extern const TextTable data_ov016_02268e30;
extern const TextTable data_ov016_02268e78;
extern char *GameText_Get(int id);
extern void func_ov000_021c0c8c(char *string, int waits);

void func_ov016_022612f4(int index) {
    Ov016Work *work = &data_ov016_02269080;
    TextOffsets offsets = data_ov016_022685fc;

    switch (work->unk898) {
    case 0:
    case 1:
        if (work->unk890_24 != 0) {
            return;
        }
        func_ov000_021c0c8c(GameText_Get(index + 0x141 + offsets.unk0[work->unk898]), 0);
        return;
    case 2: {
        TextTable table = data_ov016_02268e30;

        if (work->unk890_24 != 0) {
            func_ov000_021c0c8c(GameText_Get(table.unk0[work->unk890_0][work->unk890_16]), 0);
        } else {
            func_ov000_021c0c8c(GameText_Get(table.unk0[0][work->unk890_0]), 0);
        }
        return;
    }
    case 3: {
        TextTable table = data_ov016_02268e78;

        if (work->unk890_24 != 0) {
            func_ov000_021c0c8c(GameText_Get(table.unk0[work->unk890_0][work->unk890_16]), 0);
        } else {
            func_ov000_021c0c8c(GameText_Get(table.unk0[0][work->unk890_0]), 0);
        }
        return;
    }
    }
}
