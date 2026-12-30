typedef struct {
    unsigned char pad0[0x3c];
    unsigned int unk3c_0 : 16;
    unsigned int unk3c_16 : 1;
    unsigned int unk3c_17 : 15;
} Struct_ov000_0225d1d4;

extern Struct_ov000_0225d1d4 data_ov000_0225d1d4;

extern int func_02008274(void);
extern int func_0201e4f8(void);
extern void Scene_SetFunction(void (*callback)(void));
extern int func_02007ef8(void);

int func_ov000_021c30a4(void) {
    Struct_ov000_0225d1d4 *state = &data_ov000_0225d1d4;

    if (!func_02008274()) {
        Scene_SetFunction((void (*)(void))func_0201e4f8);
    }
    state->unk3c_16 = func_02007ef8();
    return 1;
}
