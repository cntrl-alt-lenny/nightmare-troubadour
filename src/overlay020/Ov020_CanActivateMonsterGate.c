typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_0228105c[];
extern int Ov020_CountTributableMonstersExcept(int tributingPlayer, int excludeKey);

int Ov020_CanActivateMonsterGate(Ov020Effect *effect) {
    if (Ov020_CountTributableMonstersExcept(effect->player, -1) == 0) {
        return 0;
    }
    return data_ov020_0228105c[effect->player & 1].unk0 != 0;
}
