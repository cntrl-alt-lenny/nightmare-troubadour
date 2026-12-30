typedef unsigned char u8;
typedef unsigned int u32;

typedef int (*SceneStep)(void);

typedef struct SharedState {
    SceneStep scene;
    u8 pad4[0x2c];
    int unk30;
    int unk34;
    int unk38;
    u8 pad3c[0xb14];
    int unkb50;
    int unkb54;
    int unkb58;
    int unkb5c;
    int unkb60;
} SharedState;

typedef struct {
    u8 unk0[4];
} Struct_02068128;

extern SceneStep data_02117c78;
extern SharedState gSharedState;
extern const Struct_02068128 data_02068128;

extern int func_02008030(void);
extern void func_02005ffc(SceneStep scene);
extern void func_02009e54(void);
extern void func_0200a0e4(void);
extern void func_02009f6c(void);
extern int func_0200a044(void);
extern void func_02009e84(int duelist);
extern void func_02008568(void);
extern void func_02012000(int duelist, int duelType, int value);
extern void func_02018e18(int id, int x, int y);
extern void func_02018b64(int arg0);
extern void func_02012f6c(void);
extern u32 func_020188ec(void);
extern unsigned int func_020189e0(void);
extern int func_02009f3c(void);
extern u32 func_020188c8(void);
extern void func_020084e8(void);
extern SceneStep Scene_RequestByMode(int mode);
extern int func_0201e4f8(void);

int func_02009240(void) {
    SharedState *state = &gSharedState;

    if (data_02117c78 != 0) {
        if (data_02117c78() != 0) {
            switch (state->unkb50) {
            case 5:
                state->unkb50 = 0;
                break;
            case 2:
                if (state->unk30 != 0 && state->unk34 != 0) {
                    state->unkb50 = 0x3e;
                } else {
                    if (func_02008030() == 0) {
                        func_02005ffc(func_0201e4f8);
                    }
                    func_02009e54();
                }
                break;
            case 0x17:
                switch (state->unk34) {
                case 0:
                    switch (state->unk30) {
                    case 10:
                        func_0200a0e4();
                        state->unkb50 = 0x26;
                        break;
                    case 11:
                        func_0200a0e4();
                        state->unkb50 = 0x1c;
                        state->unk30 = 0;
                        break;
                    case 0x34:
                        func_0200a0e4();
                        state->unkb50 = 10;
                        state->unk30 = 0;
                        break;
                    case 0x36:
                        func_02009f6c();
                        break;
                    case 0x63:
                        func_0200a0e4();
                        state->unkb50 = 0x20;
                        break;
                    case 1:
                        gSharedState.unk30 = 0;
                        func_0200a0e4();
                        state->unkb50 = 12;
                        break;
                    case 4:
                        func_0200a0e4();
                        state->unkb50 = 0x26;
                        break;
                    case 0:
                        func_0200a0e4();
                        state->unkb50 = 10;
                        state->unk30 = 0;
                        break;
                    }
                    break;
                case 1:
                    switch (state->unk30) {
                    case 10:
                        func_0200a0e4();
                        state->unkb50 = 0x28;
                        break;
                    case 11:
                        func_0200a0e4();
                        state->unkb50 = 0x1e;
                        state->unk30 = 0;
                        break;
                    case 0x14: {
                        Struct_02068128 table = data_02068128;

                        gSharedState.unk30 = table.unk0[gSharedState.unk38];
                        func_0200a0e4();
                        state->unkb50 = 0x36;
                        break;
                    }
                    case 0x34:
                        state->unkb50 = func_0200a044() - 1;
                        state->unk30 = 0;
                        break;
                    case 0x36:
                        func_02009f6c();
                        break;
                    case 0x63:
                        func_0200a0e4();
                        state->unkb50 = 0x20;
                        break;
                    case 1:
                        func_0200a0e4();
                        state->unkb50 = 0x12;
                        break;
                    case 2:
                        func_0200a0e4();
                        state->unkb50 = 0x10;
                        break;
                    case 3:
                        state->unk30 = 0;
                        func_0200a0e4();
                        state->unkb50 = 0x2e;
                        break;
                    case 0:
                        state->unkb50 = func_0200a044() - 1;
                        state->unk30 = 0;
                        break;
                    }
                    break;
                case 2:
                case 3:
                    switch (state->unk30) {
                    case 10:
                        func_0200a0e4();
                        state->unkb50 = 0x28;
                        break;
                    case 11:
                        func_0200a0e4();
                        state->unkb50 = 0x1e;
                        state->unk30 = 0;
                        break;
                    case 0x63:
                        func_0200a0e4();
                        state->unkb50 = 0x20;
                        break;
                    case 0x32:
                        func_02009e84(gSharedState.unk38);
                        func_0200a0e4();
                        state->unkb50 = 6;
                        break;
                    case 0x33:
                        func_0200a0e4();
                        state->unkb50 = 0x12;
                        break;
                    case 0x34:
                        state->unkb50 = func_0200a044() - 1;
                        state->unk30 = 0;
                        break;
                    case 0x35:
                        func_0200a0e4();
                        state->unkb50 = 12;
                        break;
                    case 0x36:
                        func_02009f6c();
                        break;
                    }
                    break;
                }
                break;
            case 0x3f:
                if (state->unk30 == 0) {
                    state->unkb50 = 1;
                } else {
                    func_02008568();
                    func_02009e54();
                }
                break;
            case 0xd:
                switch (state->unk30) {
                case 0:
                    func_0200a0e4();
                    state->unkb50 = 14;
                    break;
                case 2:
                    func_0200a0e4();
                    state->unkb50 = 8;
                    break;
                case 1:
                    func_0200a0e4();
                    state->unkb50 = 0x18;
                    state->unk30 = 0;
                    break;
                case 3:
                    state->unk34 = 0;
                    state->unk30 = 1;
                    state->unkb50 = func_0200a044() - 1;
                    break;
                }
                break;
            case 0xf:
                state->unkb50 = func_0200a044() - 1;
                gSharedState.unk30 = 0;
                break;
            case 3:
                func_02012000(gSharedState.unk30, 0, 0);
                break;
            case 0xb:
                if (gSharedState.unk30 == -1) {
                    switch (gSharedState.unk34) {
                    case 1:
                        state->unk30 = 0;
                        state->unk34 = 1;
                        func_0200a0e4();
                        state->unkb50 = 0x16;
                        break;
                    case 0x33:
                        func_02018e18(0, 0x100000, 0x100000);
                        func_02018b64(1);
                        /* fall through */
                    case 2:
                        state->unk30 = 0;
                        state->unk34 = 0;
                        state->unkb50 = func_0200a044() - 1;
                        break;
                    case 3:
                        func_0200a0e4();
                        state->unkb50 = 0x34;
                        break;
                    case 4:
                        state->unk30 = 0;
                        state->unk34 = 2;
                        func_0200a0e4();
                        state->unkb50 = 0x16;
                        break;
                    case 5:
                        state->unk30 = 0;
                        state->unk34 = 3;
                        func_0200a0e4();
                        state->unkb50 = 0x16;
                        break;
                    case 10:
                        state->unkb50 = 0x3c;
                        break;
                    case 11:
                        state->unkb50 = 0x38;
                        break;
                    case 0x32:
                        func_0200a0e4();
                        state->unkb50 = 0x1a;
                        state->unk30 = 1;
                        break;
                    case 0x34:
                        func_0200a0e4();
                        state->unkb50 = 0x24;
                        break;
                    default:
                        state->unk30 = 0;
                        state->unk34 = 0;
                        state->unkb50 = func_0200a044() - 1;
                        break;
                    }
                } else {
                    func_02009e84(gSharedState.unk30);
                    func_0200a0e4();
                    state->unkb50 = 6;
                }
                break;
            case 0x39:
                state->unk30 = 0;
                state->unk34 = 0;
                state->unkb50 = 0x16;
                func_02018e18(0, 0x100000, 0x100000);
                func_02018b64(1);
                func_02012f6c();
                break;
            case 7:
                if (func_020188ec() != 0 && func_020189e0() != 0 && func_02009f3c() == 0 && func_020188c8() == 0) {
                    if (func_020188ec() == 2) {
                        state->unkb50 = 0x40;
                    } else {
                        state->unkb50 = 0x3c;
                    }
                } else {
                    state->unkb50 = func_0200a044() - 1;
                    if (state->unkb50 == 10) {
                        state->unk30 = 0;
                    }
                }
                break;
            case 9:
                if (gSharedState.unk34 != 0) {
                    gSharedState.unk30 = 0x32;
                    func_0200a0e4();
                    state->unkb50 = 0x20;
                } else {
                    state->unkb50 = func_0200a044() - 1;
                }
                break;
            case 0x11:
                if (gSharedState.unk30 != 0) {
                    state->unkb50 = 0x3a;
                } else {
                    state->unkb50 = func_0200a044() - 1;
                }
                break;
            case 0x13:
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x2f:
                if (gSharedState.unk30 != 0) {
                    func_0200a0e4();
                    state->unkb50 = 0x30;
                } else {
                    state->unkb50 = func_0200a044() - 1;
                    state->unk30 = 3;
                }
                break;
            case 0x31:
                state->unk30 = 1;
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x15:
                state->unkb50 = func_0200a044() - 1;
                gSharedState.unk30 = 1;
                break;
            case 0x19:
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x1b:
                state->unkb50 = func_0200a044() - 1;
                state->unk30 = 2;
                break;
            case 0x1d:
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x1f:
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x23:
            case 0x25:
            case 0x27:
            case 0x29:
                switch (gSharedState.unk30) {
                case 0:
                    switch (state->unkb50) {
                    case 0x23:
                        state->unk30 = 4;
                        state->unk34 = 0;
                        state->unkb50 = func_0200a044() - 1;
                        break;
                    case 0x27:
                        state->unk30 = 4;
                        state->unk34 = 0;
                        state->unkb50 = func_0200a044() - 1;
                        break;
                    case 0x29:
                        state->unk34 = 1;
                        state->unk30 = -1;
                        state->unkb50 = func_0200a044() - 1;
                        break;
                    case 0x25:
                        state->unkb50 = func_0200a044() - 1;
                        state->unk30 = 1;
                        break;
                    }
                    break;
                case 1:
                    gSharedState.unk30 = 0;
                    func_0200a0e4();
                    state->unkb50 = 0x2a;
                    break;
                case 2:
                    gSharedState.unk30 = 0;
                    func_0200a0e4();
                    state->unkb50 = 0x14;
                    break;
                case 3:
                    func_0200a0e4();
                    state->unkb50 = 0x2c;
                    break;
                }
                break;
            case 0x2b:
                switch (gSharedState.unk30) {
                case 1:
                    gSharedState.unk30 = 1;
                    func_0200a0e4();
                    state->unkb50 = 0x14;
                    break;
                case 2:
                    gSharedState.unk30 = 2;
                    func_0200a0e4();
                    state->unkb50 = 0x14;
                    break;
                case 3:
                    gSharedState.unk30 = 1;
                    func_0200a0e4();
                    state->unkb50 = 0x32;
                    break;
                default:
                    state->unkb50 = func_0200a044() - 1;
                    break;
                }
                break;
            case 0x2d:
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x21:
                switch (gSharedState.unk30) {
                case 0x32:
                    state->unkb50 = func_0200a044() - 1;
                    break;
                case 0x63:
                    state->unkb50 = func_0200a044() - 1;
                    break;
                }
                break;
            case 0x33:
                state->unkb50 = func_0200a044() - 1;
                gSharedState.unk30 = 1;
                break;
            case 0x37:
                state->unkb50 = func_0200a044() - 1;
                state->unk34 = 1;
                state->unk30 = -1;
                break;
            case 0x35:
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x3b:
                state->unkb50 = func_0200a044() - 1;
                break;
            case 0x41:
                state->unkb50 = 0x3c;
                break;
            case 0x3d:
                state->unkb50 = 1;
                func_020084e8();
                break;
            }
            state->unkb50++;
            data_02117c78 = Scene_RequestByMode(state->unkb50);
            state->unkb54 = 0;
            state->unkb58 = 0;
            state->unkb5c = 0;
            state->unkb60 = 0;
        }
        return 0;
    }
    if (state->unkb50 != 0) {
        return 1;
    }
    data_02117c78 = Scene_RequestByMode(state->unkb50);
    return 0;
}
