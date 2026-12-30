typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int enabled;
    int visible;
    int unk8;
    int turnPlayer;
    int unk10;
    char pad14[0x10];
    int unk24[2];
    int unk2c[2];
    char pad34[0x28];
    int unk5c;
    int unk60;
} Ov020DuelStatus;

typedef struct {
    char pad0[0x42];
    u16 unk42;
} Unk02094c60;

typedef struct {
    char pad0[0xb84];
    int unkB84;
} SharedState;

extern Unk02094c60 data_02094c60;
extern SharedState gSharedState;

extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void GX_SetBankForOBJ(int banks);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void func_ov020_0226e73c(Ov020DuelStatus *unused);
extern void func_ov020_0226e5d8(Ov020DuelStatus *status, int player, int face);
extern void func_ov020_0226e4ac(Ov020DuelStatus *status, int player);
extern void func_ov020_0226e3c0(Ov020DuelStatus *status, int index);
extern void func_ov020_0226e2c0(void *unused, int kind, int number);

#define REG_DISPCNT (*(volatile u32 *)0x04000000)

void func_ov020_0226e7d4(Ov020DuelStatus *status, int visible) {
    u32 planes;

    status->visible = visible;
    status->unk5c = data_02094c60.unk42 == 0;
    if (status->enabled == 0) {
        return;
    }
    if (visible) {
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0x1e) << 8);
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        GX_SetBankForOBJ(0x60);
        REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x10;
        Layer_SetSpriteMapping(4, 0);
        func_ov020_0226e73c(status);
        func_ov020_0226e5d8(status, 0, status->unk2c[0]);
        func_ov020_0226e5d8(status, 1, status->unk2c[1]);
        func_ov020_0226e4ac(status, status->turnPlayer);
        func_ov020_0226e3c0(status, status->unk10);
        if (status->unk60) {
            func_ov020_0226e2c0(status, gSharedState.unkB84, 1);
        }
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~0x1e) << 8);
    }
}
