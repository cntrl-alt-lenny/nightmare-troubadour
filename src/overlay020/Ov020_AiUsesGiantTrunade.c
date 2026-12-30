typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern int Ov020_FindFaceUpSpellOrTrap(int player, int cardId);
extern int Ov020_CountMonsters(int player);
extern int Ov020_CountSpellsAndTraps(int a);
extern int Ov020_GetEquippedSlot(int player, int slot);
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);

int Ov020_AiUsesGiantTrunade(Ov020Effect *effect) {
    int location;

    if (Ov020_FindFaceUpSpellOrTrap(effect->player, 0x1366) >= 0) {
        return 1;
    }
    if (Ov020_CountMonsters(1 - effect->player) == 0 && Ov020_CountMonsters(effect->player) != 0 &&
            Ov020_CountSpellsAndTraps(1 - effect->player) > 0) {
        return 1;
    }
    location = Ov020_FindFaceUpSpellOrTrap(effect->player, 0x137d);
    if (location >= 0) {
        location = Ov020_GetEquippedSlot(effect->player, location);
        if (location == 0xffff) {
            return 1;
        }
        switch (Ov020_GetSlot((u8)location, (u8)(location >> 8))->id) {
        case 0xfd6:
        case 0x11e4:
            return 1;
        }
    }
    return 0;
}
