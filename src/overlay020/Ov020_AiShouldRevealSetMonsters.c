typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

extern UnkPlayer gOv020_Duel[];
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);

int Ov020_AiShouldRevealSetMonsters(Ov020Effect *effect) {
    int i, j;
    int count = 0;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov020_GetSlot(i, j)->id != 0) {
                if (Card_IsEffectMonster(Ov020_GetSlot(i, j)->id) != 0) {
                    count++;
                }
            }
        }
    }
    if (gOv020_Duel[(1 - effect->player) & 1].unk0 <= count * 500) {
        return 1;
    }
    count = 0;
    for (j = 0; j < 5; j++) {
        if (Ov020_GetSlot(1 - effect->player, j)->id != 0 &&
            Ov020_GetSlot(1 - effect->player, j)->unkC == 0) {
            count++;
        }
        if (Ov020_GetSlot(effect->player, j)->id != 0 &&
            Ov020_GetSlot(effect->player, j)->unkC == 0) {
            if (Card_GetFlipKind(Ov020_GetSlot(effect->player, j)->id) != 0) {
                return 0;
            }
        }
    }
    return count > 0;
}
