typedef unsigned char u8;

typedef void (*SceneStep)(void);
typedef int (*StepFunc)(void);

typedef struct SharedState {
    SceneStep scene;
    u8 pad4[0xb50];
    int unkb54;
} SharedState;

extern SharedState gSharedState;
extern StepFunc data_02069968[];

int func_0201e4f8(void) {
    StepFunc step = data_02069968[gSharedState.unkb54];

    if (step != 0) {
        if (step() != 0) {
            gSharedState.unkb54++;
        }
        return 0;
    }
    return 1;
}
