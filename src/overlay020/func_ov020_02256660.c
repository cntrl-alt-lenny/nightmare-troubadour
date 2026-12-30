typedef unsigned int u32;

/* 32 bits at a time: PA with PB, PC with PD */
#define REG_DB_BG2PA (*(volatile u32 *)0x04001020)
#define REG_DB_BG2PC (*(volatile u32 *)0x04001024)
#define REG_DB_BG2X (*(volatile u32 *)0x04001028)
#define REG_DB_BG2Y (*(volatile u32 *)0x0400102c)
#define REG_DB_BG3PA (*(volatile u32 *)0x04001030)
#define REG_DB_BG3PC (*(volatile u32 *)0x04001034)
#define REG_DB_BG3X (*(volatile u32 *)0x04001038)
#define REG_DB_BG3Y (*(volatile u32 *)0x0400103c)

typedef struct {
    char pad0[0x84];
    u32 unk84;
    u32 unk88;
    u32 unk8c;
    u32 unk90;
    u32 unk94;
    u32 unk98;
    u32 unk9c;
    u32 unka0;
    char pada4[0x8];
    int unkac;
} Unk_02282ac8;

typedef struct {
    char pad0[0x28];
    int unk28;
    int unk2c;
} Struct_02094160;

typedef struct Unk_02282b80 Unk_02282b80;
typedef struct Ov020Banner Ov020Banner;
typedef struct Unk_02282c80 Unk_02282c80;
typedef struct Unk_022834ac Unk_022834ac;
typedef struct Unk_02282ec4 Unk_02282ec4;
typedef struct Unk_02283540 Unk_02283540;
typedef struct Ov020StatusPanel Ov020StatusPanel;
typedef struct Ov020CardText Ov020CardText;
typedef struct Unk_022835d4 Unk_022835d4;
typedef struct Ov020SpriteEffect Ov020SpriteEffect;
typedef struct OamManager OamManager;

extern Unk_02282ac8 data_ov020_02282ac8;
extern Struct_02094160 gSharedState;
extern Unk_02282b80 data_ov020_02282b80;
extern Ov020Banner data_ov020_02282eb4;
extern Unk_02282c80 data_ov020_02282c80;
extern Unk_022834ac data_ov020_022834ac;
extern Unk_02282ec4 data_ov020_02282ec4;
extern Unk_02283540 data_ov020_02283540;
extern Ov020StatusPanel data_ov020_02283560;
extern Ov020CardText data_ov020_022835c4;
extern Unk_022835d4 data_ov020_022835d4;
extern Ov020SpriteEffect data_ov020_02284280;
extern OamManager data_ov020_02282b14;
extern OamManager gOv020_BoardOamManager;
extern u32 data_02067c84;
extern u32 data_02093e54;

extern void func_02005d1c(void);
extern void func_020065f8(void);
extern void func_ov020_02259348(Unk_02282b80 *self);
extern void func_ov020_02264160(Ov020Banner *banner);
extern void func_ov020_0225cf54(Unk_02282c80 *self);
extern void func_ov020_0226a28c(Unk_022834ac *self);
extern void func_ov020_02266fe4(Unk_02282ec4 *self);
extern void func_ov020_0226b620(Unk_02283540 *self);
extern void func_ov020_0226dcf4(Ov020StatusPanel *self);
extern void Ov020_UpdateCardText(Ov020CardText *view);
extern void func_ov020_02273c68(Unk_022835d4 *self);
extern void Ov020_UpdateSpriteEffects(Ov020SpriteEffect *effects);
extern int ScriptPlayer_Update(void);
extern void func_0200b2dc(void);
extern int func_ov020_021ba040(void);
extern void func_ov020_02263e00(Ov020Banner *banner);
extern void func_ov020_0225ad7c(Unk_02282c80 *self);
extern void func_ov020_02269f5c(Unk_022834ac *self);
extern void func_ov020_02266f90(Unk_02282ec4 *self);
extern void func_ov020_0226adf0(Unk_02283540 *self);
extern void func_ov020_0226c340(Ov020StatusPanel *self);
extern void func_ov020_0226e9c4(Ov020CardText *view);
extern void func_ov020_02273c64(Unk_022835d4 *self);
extern void func_ov020_022763f8(Ov020SpriteEffect *effects);
extern int ScriptPlayer_Draw(void);
extern void func_0200aec4(void);
extern void NNS_G2dApplyOamManagerToHW(OamManager *manager);
extern void func_02035868(OamManager *manager);
extern int func_0202d420(void);

int func_ov020_02256660(void) {
    int result;
    int i;

    if (data_ov020_02282ac8.unk84 != 0) {
        REG_DB_BG2PA = data_ov020_02282ac8.unk84;
        REG_DB_BG2PC = data_ov020_02282ac8.unk88;
        REG_DB_BG2X = data_ov020_02282ac8.unk8c;
        REG_DB_BG2Y = data_ov020_02282ac8.unk90;
        data_ov020_02282ac8.unk84 = 0;
    }
    if (data_ov020_02282ac8.unk94 != 0) {
        REG_DB_BG3PA = data_ov020_02282ac8.unk94;
        REG_DB_BG3PC = data_ov020_02282ac8.unk98;
        REG_DB_BG3X = data_ov020_02282ac8.unk9c;
        REG_DB_BG3Y = data_ov020_02282ac8.unka0;
        data_ov020_02282ac8.unk94 = 0;
    }
    for (i = 0; i <= (gSharedState.unk28 < 4 ? gSharedState.unk28 : 4); i++) {
        if (i > 0) {
            func_02005d1c();
            func_020065f8();
            gSharedState.unk2c++;
        }
        if (data_ov020_02282ac8.unkac != 0) {
            data_ov020_02282ac8.unkac--;
        }
        func_ov020_02259348(&data_ov020_02282b80);
        func_ov020_02264160(&data_ov020_02282eb4);
        func_ov020_0225cf54(&data_ov020_02282c80);
        func_ov020_0226a28c(&data_ov020_022834ac);
        func_ov020_02266fe4(&data_ov020_02282ec4);
        func_ov020_0226b620(&data_ov020_02283540);
        func_ov020_0226dcf4(&data_ov020_02283560);
        Ov020_UpdateCardText(&data_ov020_022835c4);
        func_ov020_02273c68(&data_ov020_022835d4);
        Ov020_UpdateSpriteEffects(&data_ov020_02284280);
        ScriptPlayer_Update();
        func_0200b2dc();
        result = func_ov020_021ba040();
        if (result != 0) {
            break;
        }
    }
    func_ov020_02263e00(&data_ov020_02282eb4);
    func_ov020_0225ad7c(&data_ov020_02282c80);
    func_ov020_02269f5c(&data_ov020_022834ac);
    func_ov020_02266f90(&data_ov020_02282ec4);
    func_ov020_0226adf0(&data_ov020_02283540);
    func_ov020_0226c340(&data_ov020_02283560);
    func_ov020_0226e9c4(&data_ov020_022835c4);
    func_ov020_02273c64(&data_ov020_022835d4);
    func_ov020_022763f8(&data_ov020_02284280);
    ScriptPlayer_Draw();
    func_0200aec4();
    NNS_G2dApplyOamManagerToHW(&data_ov020_02282b14);
    NNS_G2dApplyOamManagerToHW(&gOv020_BoardOamManager);
    func_02035868(&data_ov020_02282b14);
    func_02035868(&gOv020_BoardOamManager);
    *(volatile u32 *)0x04000540 = (data_02067c84 << 1) | data_02093e54;
    if (result != 0) {
        return func_0202d420() < 0x29;
    }
    return 0;
}
