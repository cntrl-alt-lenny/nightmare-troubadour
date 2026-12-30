typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unk0;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern UnkCount data_ov020_0228105c[];
extern int Ov020_CountFaceUpMonstersOfAttribute(int player, int attribute);
extern int func_ov020_021c3eac(int player);

int Ov020_CanActivateFuhRinKaZan(Ov020Effect *effect) {
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 3) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 3) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 4) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 4) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 5) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 5) == 0) {
        return 0;
    }
    if (Ov020_CountFaceUpMonstersOfAttribute(effect->player, 6) == 0 &&
        Ov020_CountFaceUpMonstersOfAttribute(1 - effect->player, 6) == 0) {
        return 0;
    }
    if (func_ov020_021c3eac(1 - effect->player) == 0 &&
        data_ov020_02281058[(1 - effect->player) & 1].unk0 == 0 &&
        data_ov020_0228105c[effect->player & 1].unk0 < 2) {
        return 0;
    }
    return 1;
}
