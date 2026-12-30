typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

extern Unk_Player gOv020_Duel_DeckCount[];
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect,
                                                      Ov020Effect *unusedContext);

int Ov020_CanActivateDarkMagicCurtain(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if ((Ov020_GetSlot(effect->player, 11)->unk14 >> 16) & 1) {
        return 0;
    }
    return gOv020_Duel_DeckCount[effect->player & 1].unk0 != 0;
}
