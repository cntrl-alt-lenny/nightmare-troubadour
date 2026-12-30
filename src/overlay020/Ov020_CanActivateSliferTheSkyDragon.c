typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} Ov020SummonEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u8 pad4[0x14 - 0x4];
    Ov020SummonEvent summon;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6fc0(int player, int slot);

int Ov020_CanActivateSliferTheSkyDragon(Ov020Effect *effect) {
    Ov020SummonEvent *summon = &effect->summon;

    if (summon->player == effect->player) {
        return 0;
    }
    if (func_ov020_021ca8b8(summon->player, summon->slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(summon->player, summon->slot)->unkC == 0) {
        return 0;
    }
    return func_ov020_021c6fc0(summon->player, summon->slot) <= 2000;
}
