typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    int player;
    int slot;
    int unk8;
    int copy;
    u8 pad10[0xc];
    int unk1C;
    u8 pad20[8];
} Unk_0227f948;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_0227f948 data_ov020_0227f948[];
extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021d6f18(Ov020Effect *effect, int combatant, int flags);
extern int Ov020_RemoveSlotFromPlay(Ov020Effect *effect, int player, int slot, int flags);

int Ov020_ResolveRemoveBothBattleMonsters(Ov020Effect *effect) {
    int i;

    for (i = 0; i < 2; i++) {
        Unk_0227f948 *card = &data_ov020_0227f948[data_ov020_0228204c.unk9B0 ^ i];

        if (card->unk1C != 0) {
            func_ov020_021d6f18(effect, i, 0);
        } else if (card->copy == func_ov020_021ca8b8(card->player, card->slot)->player
                                 + (func_ov020_021ca8b8(card->player, card->slot)->index << 1)) {
            Ov020_RemoveSlotFromPlay(effect, card->player, card->slot, 0);
        }
    }
    return 0;
}
