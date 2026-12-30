typedef struct {
    int unk0;
    int unk4;
} UnkStruct_020192dc;

typedef struct {
    unsigned char pad0[0x3c0];
    UnkStruct_020192dc unk3c0;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

UnkStruct_020192dc *func_020192dc(void) {
    return &func_02019a88()->unk3c0;
}
