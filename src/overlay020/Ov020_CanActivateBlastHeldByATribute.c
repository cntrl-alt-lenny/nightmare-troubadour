typedef unsigned char u8;
typedef unsigned short u16;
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
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 1;
    u32 unk0_15 : 17;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int player;
    int other;
    int unk8;
    u8 padC[0x1c - 0xc];
    int slot;
    int otherSlot;
} Ov020Battle;

extern Ov020Battle gOv020_Battle;
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202af8c(int card);
extern int Card_IsToken(int id);

int Ov020_CanActivateBlastHeldByATribute(Ov020Effect *effect) {
    u32 id;

    if (effect->event != 0x12) {
        return 0;
    }
    if (gOv020_Battle.player != 1 - effect->player) {
        return 0;
    }
    id = func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->unk0;
    if (id == 0) {
        return 0;
    }
    if (func_0202af8c(id) == 0 && Card_IsToken(id) == 0) {
        if (func_ov020_021ca8b8(gOv020_Battle.player, gOv020_Battle.slot)->unk0_14) {
            return 1;
        }
    }
    return 0;
}
