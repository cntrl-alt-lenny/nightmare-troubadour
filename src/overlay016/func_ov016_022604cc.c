typedef unsigned char u8;

typedef struct {
    char pad0[0x890];
    int unk890_0 : 8;
    int unk890_8 : 16;
    int unk890_24 : 4;
    int unk890_28 : 4;
    char pad894[4];
    signed char unk898;
} Ov016Work;

typedef struct {
    char pad0[0x20];
    u8 unk20[0xd8];
} Ov016Record;

extern Ov016Work data_ov016_02269080;
extern Ov016Record data_ov016_02262f4c[];

int func_ov016_022604cc(void) {
    Ov016Record *record = &data_ov016_02262f4c[data_ov016_02269080.unk898];

    if (data_ov016_02269080.unk890_24 == 0) {
        return record->unk20[0];
    }
    return record->unk20[data_ov016_02269080.unk890_0];
}
