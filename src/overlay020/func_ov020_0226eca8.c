typedef struct Script Script;

typedef struct {
    Script *script;
} Ov020CardText;

#define REG_3D_CONTROL (*(volatile unsigned short *)0x04000060)
#define REG_BG2CNT (*(volatile unsigned short *)0x0400000c)
#define REG_BG3CNT (*(volatile unsigned short *)0x0400000e)
#define REG_VIEWPORT (*(volatile unsigned int *)0x04000580)
#define REG_MTX_POP (*(volatile unsigned int *)0x0400044c)

extern char data_0206f850[];
extern int Vram_ResetBgBanks(void);
extern void GX_SetBankForBG(int banks);
extern void G3X_InitMtxStack(void);
extern void G3X_SetClearColor(int colour, int alpha, short depth, int polygonId, int fog);
extern Script *func_0201f130(void *entry);
extern int Script_Start(Script *script);
extern int Script_GetSharedValue(int index);
extern int func_020202fc(int index, int value);
extern int func_0201efbc(void *ptr);
extern void func_02028d60(int arg0);

void func_ov020_0226eca8(Ov020CardText *view, int visible) {
    if (visible != 0) {
        Vram_ResetBgBanks();
        GX_SetBankForBG(0x60);
        G3X_InitMtxStack();

        REG_3D_CONTROL &= 0xffffcffd;
        REG_3D_CONTROL = (REG_3D_CONTROL & ~0x3000) | 0x10;
        G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);

        REG_VIEWPORT = 0xbfff0000;
        REG_MTX_POP = 0;

        REG_BG2CNT &= ~3;
        REG_BG2CNT = (REG_BG2CNT & 0x43) | 0xe00;
        REG_BG3CNT &= ~3;
        REG_BG3CNT = (REG_BG3CNT & 0x43) | 0xf00;

        if (view->script == 0) {
            view->script = func_0201f130(data_0206f850);
        }
        Script_Start(view->script);
        func_020202fc(0, Script_GetSharedValue(0) | 4);
    } else {
        if (view->script != 0) {
            func_0201efbc(view->script);
            view->script = 0;
        }
        func_020202fc(0, Script_GetSharedValue(0) & ~4);
    }
    func_02028d60(visible);
}
