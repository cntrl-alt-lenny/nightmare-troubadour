typedef unsigned int u32;

typedef struct {
    char pad0[0x494];
    u32 unk494_0 : 5;
} Ov015State;

typedef struct {
    char pad0[0xb64];
    int unkB64;
    int unkB68;
} SharedState;

extern Ov015State data_ov015_0226b4a8;
extern SharedState gSharedState;

extern int func_020192f8(void);
extern int func_0201345c(int id);
extern int func_02013834(int arg0);
extern void func_0202d7fc(int a, int b, int c, int d);

void func_ov015_0226517c(void) {
    int track = data_ov015_0226b4a8.unk494_0 ? 6 : 5;
    int override = func_020192f8();

    if (override != 0) {
        track = override;
    }
    if (func_02013834(func_0201345c(9))) {
        return;
    }
    if (track == 0) {
        return;
    }
    gSharedState.unkB68 = gSharedState.unkB64;
    gSharedState.unkB64 = track;
    func_0202d7fc(track, 1, 0, -1);
}
