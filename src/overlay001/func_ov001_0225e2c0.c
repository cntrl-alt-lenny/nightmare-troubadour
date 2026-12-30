typedef struct {
    char pad0[0xb54];
    int unkb54;
    int unkb58;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern int (*data_ov001_02263030[])(void);

int func_ov001_0225e2c0(void) {
    int (*func)(void) = data_ov001_02263030[gSharedState.unkb54];

    if (func != 0) {
        if (func() != 0) {
            gSharedState.unkb54++;
            gSharedState.unkb58 = 0;
        }
        return 0;
    }
    return 1;
}
