#include "../game/shared_scene.h"

typedef struct {
    u8 unk0[4];
} Struct_02068128;

extern SceneStep data_021163b8;
extern const Struct_02068128 data_020674e8;

extern int func_02007f54(void);
extern void Scene_SetFunction(SceneStep scene);
extern void func_02009ccc(void);
extern void Scene_Push(void);
extern void func_02009de4(void);
extern int func_02009ebc(void);
extern void func_02009cfc(int duelist);
extern void func_02008470(void);
extern void func_02011e40(int duelist, int duelType, int value);
extern void func_02018c58(int id, int x, int y);
extern void func_020189a4(int arg0);
extern void func_02012dac(void);
extern u32 func_0201872c(void);
extern unsigned int func_02018820(void);
extern int func_02009db4(void);
extern u32 func_02018708(void);
extern void func_020083f0(void);
extern SceneStep Scene_RequestByMode(int mode);
extern int func_0201e350(void);

int func_020090b8(void) {
    SharedState *state = &gSharedState;

    if (data_021163b8 != 0) {
        if (data_021163b8() != 0) {
            switch (state->unkb50) {
            case 5:
                state->unkb50 = 0;
                break;
            case 2:
                if (state->result != 0 && state->choice != 0) {
                    state->unkb50 = 0x3e;
                } else {
                    if (func_02007f54() == 0) {
                        Scene_SetFunction(func_0201e350);
                    }
                    func_02009ccc();
                }
                break;
            case 0x17:
                switch (state->choice) {
                case 0:
                    switch (state->result) {
                    case 10:
                        Scene_Push();
                        state->unkb50 = 0x26;
                        break;
                    case 11:
                        Scene_Push();
                        state->unkb50 = 0x1c;
                        state->result = 0;
                        break;
                    case 0x34:
                        Scene_Push();
                        state->unkb50 = 10;
                        state->result = 0;
                        break;
                    case 0x36:
                        func_02009de4();
                        break;
                    case 0x63:
                        Scene_Push();
                        state->unkb50 = 0x20;
                        break;
                    case 1:
                        gSharedState.result = 0;
                        Scene_Push();
                        state->unkb50 = 12;
                        break;
                    case 4:
                        Scene_Push();
                        state->unkb50 = 0x26;
                        break;
                    case 0:
                        Scene_Push();
                        state->unkb50 = 10;
                        state->result = 0;
                        break;
                    }
                    break;
                case 1:
                    switch (state->result) {
                    case 10:
                        Scene_Push();
                        state->unkb50 = 0x28;
                        break;
                    case 11:
                        Scene_Push();
                        state->unkb50 = 0x1e;
                        state->result = 0;
                        break;
                    case 0x14: {
                        Struct_02068128 table = data_020674e8;

                        gSharedState.result = table.unk0[gSharedState.unk038];
                        Scene_Push();
                        state->unkb50 = 0x36;
                        break;
                    }
                    case 0x34:
                        state->unkb50 = func_02009ebc() - 1;
                        state->result = 0;
                        break;
                    case 0x36:
                        func_02009de4();
                        break;
                    case 0x63:
                        Scene_Push();
                        state->unkb50 = 0x20;
                        break;
                    case 1:
                        Scene_Push();
                        state->unkb50 = 0x12;
                        break;
                    case 2:
                        Scene_Push();
                        state->unkb50 = 0x10;
                        break;
                    case 3:
                        state->result = 0;
                        Scene_Push();
                        state->unkb50 = 0x2e;
                        break;
                    case 0:
                        state->unkb50 = func_02009ebc() - 1;
                        state->result = 0;
                        break;
                    }
                    break;
                case 2:
                case 3:
                    switch (state->result) {
                    case 10:
                        Scene_Push();
                        state->unkb50 = 0x28;
                        break;
                    case 11:
                        Scene_Push();
                        state->unkb50 = 0x1e;
                        state->result = 0;
                        break;
                    case 0x63:
                        Scene_Push();
                        state->unkb50 = 0x20;
                        break;
                    case 0x32:
                        func_02009cfc(gSharedState.unk038);
                        Scene_Push();
                        state->unkb50 = 6;
                        break;
                    case 0x33:
                        Scene_Push();
                        state->unkb50 = 0x12;
                        break;
                    case 0x34:
                        state->unkb50 = func_02009ebc() - 1;
                        state->result = 0;
                        break;
                    case 0x35:
                        Scene_Push();
                        state->unkb50 = 12;
                        break;
                    case 0x36:
                        func_02009de4();
                        break;
                    }
                    break;
                }
                break;
            case 0x3f:
                if (state->result == 0) {
                    state->unkb50 = 1;
                } else {
                    func_02008470();
                    func_02009ccc();
                }
                break;
            case 0xd:
                switch (state->result) {
                case 0:
                    Scene_Push();
                    state->unkb50 = 14;
                    break;
                case 2:
                    Scene_Push();
                    state->unkb50 = 8;
                    break;
                case 1:
                    Scene_Push();
                    state->unkb50 = 0x18;
                    state->result = 0;
                    break;
                case 3:
                    state->choice = 0;
                    state->result = 1;
                    state->unkb50 = func_02009ebc() - 1;
                    break;
                }
                break;
            case 0xf:
                state->unkb50 = func_02009ebc() - 1;
                gSharedState.result = 0;
                break;
            case 3:
                func_02011e40(gSharedState.result, 0, 0);
                break;
            case 0xb:
                if (gSharedState.result == -1) {
                    switch (gSharedState.choice) {
                    case 1:
                        state->result = 0;
                        state->choice = 1;
                        Scene_Push();
                        state->unkb50 = 0x16;
                        break;
                    case 0x33:
                        func_02018c58(0, 0x100000, 0x100000);
                        func_020189a4(1);
                        /* fall through */
                    case 2:
                        state->result = 0;
                        state->choice = 0;
                        state->unkb50 = func_02009ebc() - 1;
                        break;
                    case 3:
                        Scene_Push();
                        state->unkb50 = 0x34;
                        break;
                    case 4:
                        state->result = 0;
                        state->choice = 2;
                        Scene_Push();
                        state->unkb50 = 0x16;
                        break;
                    case 5:
                        state->result = 0;
                        state->choice = 3;
                        Scene_Push();
                        state->unkb50 = 0x16;
                        break;
                    case 10:
                        state->unkb50 = 0x3c;
                        break;
                    case 11:
                        state->unkb50 = 0x38;
                        break;
                    case 0x32:
                        Scene_Push();
                        state->unkb50 = 0x1a;
                        state->result = 1;
                        break;
                    case 0x34:
                        Scene_Push();
                        state->unkb50 = 0x24;
                        break;
                    default:
                        state->result = 0;
                        state->choice = 0;
                        state->unkb50 = func_02009ebc() - 1;
                        break;
                    }
                } else {
                    func_02009cfc(gSharedState.result);
                    Scene_Push();
                    state->unkb50 = 6;
                }
                break;
            case 0x39:
                state->result = 0;
                state->choice = 0;
                state->unkb50 = 0x16;
                func_02018c58(0, 0x100000, 0x100000);
                func_020189a4(1);
                func_02012dac();
                break;
            case 7:
                if (func_0201872c() != 0 && func_02018820() != 0 && func_02009db4() == 0 && func_02018708() == 0) {
                    if (func_0201872c() == 2) {
                        state->unkb50 = 0x40;
                    } else {
                        state->unkb50 = 0x3c;
                    }
                } else {
                    state->unkb50 = func_02009ebc() - 1;
                    if (state->unkb50 == 10) {
                        state->result = 0;
                    }
                }
                break;
            case 9:
                if (gSharedState.choice != 0) {
                    gSharedState.result = 0x32;
                    Scene_Push();
                    state->unkb50 = 0x20;
                } else {
                    state->unkb50 = func_02009ebc() - 1;
                }
                break;
            case 0x11:
                if (gSharedState.result != 0) {
                    state->unkb50 = 0x3a;
                } else {
                    state->unkb50 = func_02009ebc() - 1;
                }
                break;
            case 0x13:
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x2f:
                if (gSharedState.result != 0) {
                    Scene_Push();
                    state->unkb50 = 0x30;
                } else {
                    state->unkb50 = func_02009ebc() - 1;
                    state->result = 3;
                }
                break;
            case 0x31:
                state->result = 1;
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x15:
                state->unkb50 = func_02009ebc() - 1;
                gSharedState.result = 1;
                break;
            case 0x19:
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x1b:
                state->unkb50 = func_02009ebc() - 1;
                state->result = 2;
                break;
            case 0x1d:
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x1f:
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x23:
            case 0x25:
            case 0x27:
            case 0x29:
                switch (gSharedState.result) {
                case 0:
                    switch (state->unkb50) {
                    case 0x23:
                        state->result = 4;
                        state->choice = 0;
                        state->unkb50 = func_02009ebc() - 1;
                        break;
                    case 0x27:
                        state->result = 4;
                        state->choice = 0;
                        state->unkb50 = func_02009ebc() - 1;
                        break;
                    case 0x29:
                        state->choice = 1;
                        state->result = -1;
                        state->unkb50 = func_02009ebc() - 1;
                        break;
                    case 0x25:
                        state->unkb50 = func_02009ebc() - 1;
                        state->result = 1;
                        break;
                    }
                    break;
                case 1:
                    gSharedState.result = 0;
                    Scene_Push();
                    state->unkb50 = 0x2a;
                    break;
                case 2:
                    gSharedState.result = 0;
                    Scene_Push();
                    state->unkb50 = 0x14;
                    break;
                case 3:
                    Scene_Push();
                    state->unkb50 = 0x2c;
                    break;
                }
                break;
            case 0x2b:
                switch (gSharedState.result) {
                case 1:
                    gSharedState.result = 1;
                    Scene_Push();
                    state->unkb50 = 0x14;
                    break;
                case 2:
                    gSharedState.result = 2;
                    Scene_Push();
                    state->unkb50 = 0x14;
                    break;
                case 3:
                    gSharedState.result = 1;
                    Scene_Push();
                    state->unkb50 = 0x32;
                    break;
                default:
                    state->unkb50 = func_02009ebc() - 1;
                    break;
                }
                break;
            case 0x2d:
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x21:
                switch (gSharedState.result) {
                case 0x32:
                    state->unkb50 = func_02009ebc() - 1;
                    break;
                case 0x63:
                    state->unkb50 = func_02009ebc() - 1;
                    break;
                }
                break;
            case 0x33:
                state->unkb50 = func_02009ebc() - 1;
                gSharedState.result = 1;
                break;
            case 0x37:
                state->unkb50 = func_02009ebc() - 1;
                state->choice = 1;
                state->result = -1;
                break;
            case 0x35:
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x3b:
                state->unkb50 = func_02009ebc() - 1;
                break;
            case 0x41:
                state->unkb50 = 0x3c;
                break;
            case 0x3d:
                state->unkb50 = 1;
                func_020083f0();
                break;
            }
            state->unkb50++;
            data_021163b8 = Scene_RequestByMode(state->unkb50);
            state->step = 0;
            state->part = 0;
            state->unkb5c = 0;
            state->unkb60 = 0;
        }
        return 0;
    }
    if (state->unkb50 != 0) {
        return 1;
    }
    data_021163b8 = Scene_RequestByMode(state->unkb50);
    return 0;
}
