typedef int (*StepFunc)(void);

typedef struct {
    char pad0[0xb54];
    int unkb54;
    char padb58[0x14];
    int unkb6c;
} Struct_02094160;

extern Struct_02094160 gSharedState;
extern StepFunc data_ov019_0225fe20[];

int func_ov019_0225e2c0(void)
{
    StepFunc step = data_ov019_0225fe20[gSharedState.unkb54];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.unkb54 += 1;
        }
        return 0;
    }
    return 1;
}
