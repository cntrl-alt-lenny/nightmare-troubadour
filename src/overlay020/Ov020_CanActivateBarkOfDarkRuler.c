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
extern int func_ov020_021c6c50(int player, int slot);

int Ov020_CanActivateBarkOfDarkRuler(Ov020Effect *effect) {
    if (!(effect->event != 0x12 && effect->event != 0x13 && effect->event != 0x14)) {
        if (gOv020_Battle.player == effect->player &&
                func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->unkC != 0 &&
                func_ov020_021c6c50(gOv020_Battle.player, gOv020_Battle.slot) == 3) {
            return 1;
        }
        if (gOv020_Battle.other == effect->player &&
                func_ov020_021ca8b8(gOv020_Battle.other, gOv020_Battle.otherSlot)->unkC != 0 &&
                func_ov020_021c6c50(gOv020_Battle.other, gOv020_Battle.otherSlot) == 3) {
            return 1;
        }
    }
    return 0;
}
