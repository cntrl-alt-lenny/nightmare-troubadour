typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u8 pad0[0x414];
    Ov020CardWord unk414[0xee];
} UnkPlayer;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern UnkPlayer gOv020_Duel[];

extern int Ov020_PassesRevivalMarkCheck(Ov020CardWord *card);
extern int func_0202ab44(int card);
extern int Ov020_CountFaceUpCardsOf(int player, int id);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov020_HasFaceUpToonWorld(int arg);

int Ov020_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex) {
    Ov020CardWord *grave = gOv020_Duel[gravePlayer & 1].unk414;
    int id = grave[graveIndex].id;

    if (Ov020_PassesRevivalMarkCheck(&grave[graveIndex]) == 0) {
        return 0;
    }
    if (func_0202ab44(id) == 0) {
        return 0;
    }
    switch (id) {
    case 0x14fc:
        if (Ov020_CountFaceUpCardsOf(player, 0x1414) == 0) {
            return 0;
        }
        break;
    case 0x1578:
        if ((Ov020_GetSlot(player, 11)->unk14 >> 17) & 1) {
            return 0;
        }
        if (Ov020_SlotHasEffect(player, 11, 0x12f3) != 0) {
            return 0;
        }
        break;
    case 0x14b5:
    case 0x1571:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
        return 0;
    }
    if (Card_IsToon(id) != 0 && Card_IsSpecialSummonOnly(id) != 0 && Ov020_HasFaceUpToonWorld(player) == 0) {
        return 0;
    }
    return 1;
}
