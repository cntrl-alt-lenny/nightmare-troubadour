typedef int (*StepFunc)(void);

typedef struct {
    char pad0[0xb54];
    int unkb54;
    char padb58[0x14];
    int unkb6c;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern StepFunc data_ov011_0226bc28[];

int func_ov011_0225e314(void)
{
    StepFunc step = data_ov011_0226bc28[gSharedState.unkb54];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.unkb54 += 1;
        }
        return 0;
    }
    return 1;
}
