typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    u8 pad8[0x1c - 0x8];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFaceUpCardsOfExcept(int player, int card, int slot);

int Ov020_CanActivateRedirectAttackOnOwnMonster(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous && previous->id == effect->id) {
        return 0;
    }
    if (effect->event == 0x12 || effect->event == 0x13) {
        int player = gOv020_Battle.other;
        int slot = gOv020_Battle.otherSlot;

        if (gOv020_Battle.player == 1 - effect->player && player == effect->player && slot <= 4 &&
                func_ov020_021ca8b8(player, slot)->id != 0 &&
                Ov020_CountFaceUpCardsOfExcept(player, 0x13c7, slot) > 0) {
            return 1;
        }
    }
    return 0;
}
