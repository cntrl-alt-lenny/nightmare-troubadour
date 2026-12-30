typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} UnkCard;

typedef struct {
    UnkCard card;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[(0x7cc - 0x158) / 4];
} UnkPlayer;

typedef struct {
    u8 pad0[0x59c];
    u32 unk59c;
    int unk5a0;
    u8 pad5a4[0xc];
    int unk5b0[1];
} UnkState;

extern UnkPlayer gOv020_Duel[];
extern UnkState gOv020_Chain;
extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern int Ov020_IsSlotProhibited(int player, int slot);
extern int Ov020_IsCardProhibited(int cardId, int copy);
extern int func_ov020_02218d88(int card);
extern int func_0202a3b0(int id);
extern int Ov020_FindFreeMonsterZone(int player);
extern int Ov020_IsZoneUsable(int player, int slot);

int Ov020_GetHandOrFieldFusionAction(int player, int area, int index) {
    int id;
    int copy;
    int slot = area + index;
    u32 i;

    if (slot <= 4) {
        id = Ov020_GetSlot(player, slot)->card.id;
        copy = Ov020_GetSlot(player, slot)->card.player +
               Ov020_GetSlot(player, slot)->card.index * 2;
        if (Ov020_IsSlotProhibited(player, slot) != 0) {
            return 0;
        }
    } else if (area == 0xb) {
        id = gOv020_Duel[player & 1].unk158[index].id;
        copy = gOv020_Duel[player & 1].unk158[index].player +
               gOv020_Duel[player & 1].unk158[index].index * 2;
        if (Ov020_IsCardProhibited(id, copy) != 0) {
            return 0;
        }
    } else {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (func_ov020_02218d88(id) == 0) {
        if (func_0202a3b0(id) == 0) {
            return 0;
        }
        if (slot <= 4 && ((Ov020_GetSlot(player, slot)->unk14 >> 5) & 1) != 0) {
            return 0;
        }
        if (gOv020_Chain.unk5a0 != 0) {
            return 0;
        }
    }
    for (i = 0; i < gOv020_Chain.unk59c; i++) {
        if (copy == gOv020_Chain.unk5b0[i]) {
            return 0;
        }
    }
    if (Ov020_FindFreeMonsterZone(player) < 0 && gOv020_Chain.unk59c == 0) {
        if (slot > 4) {
            return 0;
        }
        if (Ov020_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    return 0x800;
}
