typedef struct {
    char pad0[0x30];
    int unk30;
    int unk34;
    char pad38[0xb18];
    int unkb50;
} Struct_02094160;

extern Struct_02094160 gSharedState;

extern int func_02009fb4(void);

void func_02009e54(void) {
    Struct_02094160 *state = &gSharedState;

    if (func_02009fb4() == 0) {
        state->unk34 = 0;
        state->unk30 = 0;
        state->unkb50 = 0x16;
    }
}
