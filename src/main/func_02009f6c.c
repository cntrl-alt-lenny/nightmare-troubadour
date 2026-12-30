typedef unsigned char u8;

typedef int (*SceneStep)(void);

typedef struct {
    u8 pad0[0x5c8];
    int unk5c8;
} Struct_02096fa8;

typedef struct SharedState {
    SceneStep scene;
    u8 pad4[0xb4c];
    int unkb50;
    int unkb54;
    int unkb58;
    int unkb5c;
    int unkb60;
} SharedState;

extern Struct_02096fa8 data_02096fa8;
extern int data_02117c78;
extern SharedState gSharedState;

extern int func_02009240(void);
extern void func_02005ffc(SceneStep scene);

void func_02009f6c(void) {
    data_02096fa8.unk5c8 = 0;
    data_02117c78 = 0;
    gSharedState.unkb50 = 0;
    func_02005ffc(func_02009240);
}
