typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)

typedef int (*SceneStep)(void);

typedef struct {
    u8 pad0[0x9ec];
    u32 unk9ec_0 : 16;
    u32 unk9ec_16 : 4;
    u32 unk9ec_20 : 12;
} Ov011_0227906c;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 1;
    u32 unk4_5 : 27;
} Struct_02096fa8;

typedef struct {
    char pad0[0x30];
    int unk30;
} Struct_02094160;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0xa4];
    u16 unkAC[1];
} Object;

typedef struct {
    char unk0[0x100];
} UnkRequest;

extern Ov011_0227906c data_ov011_0227906c;
extern Struct_02096fa8 data_02096fa8;
extern int data_ov011_0226c2e4[];
extern Struct_02094160 gSharedState;
extern char data_020975a8[];
extern Object data_02094d80;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void Main_SetTransferPoll(int value);
extern void func_ov000_021ba5b0(void);
extern void func_ov000_021bda24(void);
extern void func_02005be4(void);
extern void func_020062a8(int);
extern u32 func_ov011_0226bb24(void);
extern void func_ov000_021bd22c(char *dst);
extern void func_ov011_022654d0(char *dst);
extern void func_020120bc(int arg0, UnkRequest *request);
extern BOOL Wireless_HasActivity(void);
extern BOOL Wireless_IsParent(void);
extern int func_020119d4(void);
extern void func_02005ffc(void (*callback)(void));
extern void func_ov000_021bd108(Object *obj);
extern void func_ov011_0225e2c0(void);
extern void Overlay_Request(int first, int second, SceneStep start);
extern void func_020074b8(void);

int func_ov011_0225e374(void) {
    u32 result;

    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    Main_SetTransferPoll(0);
    func_ov000_021ba5b0();
    func_ov000_021bda24();
    func_02005be4();
    func_020062a8(1);
    func_020062a8(2);
    data_02096fa8.unk4_4 = data_ov011_0227906c.unk9ec_16 == 2 ? 1 : 0;
    result = func_ov011_0226bb24();
    gSharedState.unk30 = result;
    switch (data_ov011_0226c2e4[0xd40 / 4]) {
    case 0:
        if (result != 0) {
            UnkRequest request;

            func_ov000_021bd22c(request.unk0);
            func_ov011_022654d0(request.unk0);
            func_020120bc(0, &request);
        } else {
            func_ov000_021bd22c(data_020975a8);
            func_ov011_022654d0(data_020975a8);
        }
        break;
    case 1: {
        UnkRequest request;
        int isChild;

        if (Wireless_HasActivity()) {
            isChild = Wireless_IsParent() ? 0 : 1;
        } else {
            isChild = 0;
        }
        func_ov000_021bd22c(request.unk0);
        func_ov011_022654d0(request.unk0);
        func_020120bc(isChild, &request);
        func_02005ffc((void (*)(void))func_020119d4);
        break;
    }
    case 2:
        func_ov000_021bd108(&data_02094d80);
        Overlay_Request(0x16, 0xe, (SceneStep)func_ov011_0225e2c0);
        break;
    }
    func_020074b8();
    return 1;
}
