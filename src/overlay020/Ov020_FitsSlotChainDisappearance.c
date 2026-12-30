typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
    u16 pad4[2];
    u16 unk8;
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
    u8 pad0[0x4c8];
    u32 unk4C8;
    u32 pad4CC;
    u8 unk4D0[0x20];
} UnkState;

typedef struct {
    u32 unk0_0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} UnkEventDetail;

extern UnkState gOv020_Chain;
extern UnkEventDetail gOv020_Chain_EventDetails[];
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

int Ov020_FitsSlotChainDisappearance(Ov020Effect *effect, int player, int slot) {
    u32 i;

    if (Ov020_GetSlot(player, slot)->id == 0) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    if (Ov020_GetSlot(player, slot)->unkC == 0) {
        return 0;
    }
    if (func_ov020_021c0274(player, slot) == 0) {
        return 0;
    }
    if (Ov020_GetSlotAttack(player, slot) > 1000) {
        return 0;
    }
    if (effect->unk8 == 0) {
        for (i = 0; i < gOv020_Chain.unk4C8; i++) {
            switch (gOv020_Chain.unk4D0[i]) {
            case 6:
            case 7:
            case 8:
                if (player == gOv020_Chain_EventDetails[i].player && slot == gOv020_Chain_EventDetails[i].slot) {
                    return 1;
                }
                break;
            }
        }
    } else {
        return Ov020_GetSlotLinkKind(player, slot, effect->player, effect->slot) != 0;
    }
    return 0;
}
