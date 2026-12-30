typedef unsigned char u8;

typedef void (*SceneStep)(void);
typedef int (*StepFunc)(void);

typedef struct SharedState {
    SceneStep scene;
    u8 pad4[0xb50];
    int unkb54;
} SharedState;

extern SharedState gSharedState;
extern StepFunc data_ov022_02267aec[];

int func_ov022_0225e2c0(void) {
    StepFunc step = data_ov022_02267aec[gSharedState.unkb54];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.unkb54++;
        }
        return 0;
    }
    return 1;
}
