typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u8 pad0[0x14];
    int unk14;
    u8 pad18[0x7cc - 0x18];
} UnkPlayer;

extern UnkPlayer data_ov020_0228104c[];
extern int func_ov020_021c9d34(int player);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Ov020_CountMonsters(int player);

int Ov020_CanActivateSoulRelease(Ov020Effect *effect) {
    if (func_ov020_021c9d34(effect->player) == 0) {
        return 0;
    }
    if (Ov020_SlotHasEffect(effect->player, 11, 0x14a0) != 0) {
        return Ov020_CountMonsters(effect->player) > 0;
    }
    if (data_ov020_0228104c[0].unk14 != 0) {
        return 1;
    }
    return data_ov020_0228104c[1].unk14 != 0;
}
