typedef struct {
    char pad0[0x890];
    int unk890_0 : 8;
    int unk890_8 : 16;
    int unk890_24 : 4;
    int unk890_28 : 4;
} Ov016Work;

extern Ov016Work data_ov016_02269080;

int func_ov016_02261cac(void) {
    return data_ov016_02269080.unk890_0;
}
