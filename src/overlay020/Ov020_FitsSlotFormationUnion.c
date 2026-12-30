typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 6;
    u16 unk2_12 : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 unk4_5 : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[4];
    u32 unk10;
    u32 unk14;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern int func_ov020_021e4af0(Ov020Effect *effect, int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_FitsSlotEquipTarget(Ov020Effect *effect, int player, int slot);
extern int Card_IsUnion(int id);
extern int func_ov020_021c0274(int player, int slot);
extern int func_ov020_021bcb5c(int player, int slot, int sourcePlayer, int sourceSlot);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);

int Ov020_FitsSlotFormationUnion(Ov020Effect *effect, int player, int slot) {
    switch (effect->targets[2]) {
    case 1:
        if (func_ov020_021e4af0(effect, player, slot) != 0) {
            Ov020Effect card = {0};
            int i;

            card.player = player;
            card.slot = slot;
            card.unk2_12 = 3;
            card.id = func_ov020_021ca8b8(player, slot)->id;
            card.unk4_5 = func_ov020_021ca8b8(player, slot)->player + (func_ov020_021ca8b8(player, slot)->index << 1);
            for (i = 0; i <= 4; i++) {
                if (i != slot && Ov020_FitsSlotEquipTarget(&card, player, i) != 0) {
                    return 1;
                }
            }
        }
        break;
    case 2: {
        int i;
        int side;

        if (effect->player != player) {
            return 0;
        }
        if (slot < 5 || slot >= 10) {
            return 0;
        }
        if (func_ov020_021ca8b8(player, slot)->id == 0) {
            return 0;
        }
        if (Card_IsUnion(func_ov020_021ca8b8(player, slot)->id) == 0) {
            return 0;
        }
        if (func_ov020_021c0274(player, slot) == 0) {
            return 0;
        }
        for (side = 0; side < 2; side++) {
            for (i = 0; i <= 4; i++) {
                switch (func_ov020_021bcb5c(side, i, player, slot)) {
                case 10:
                case 11:
                    return 1;
                }
            }
        }
        break;
    }
    case 3: {
        int target = Ov020_GetTargetSlot(effect, 0);
        int targetPlayer = (u8)target;
        int targetSlot = (u8)((u16)target >> 8);

        if (player == targetPlayer && slot != targetSlot) {
            if (func_ov020_021ca8b8(player, slot)->id != 0) {
                Ov020Effect card = {0};

                card.player = targetPlayer;
                card.slot = targetSlot;
                card.unk2_12 = 3;
                card.id = func_ov020_021ca8b8(targetPlayer, targetSlot)->id;
                card.unk4_5 = func_ov020_021ca8b8(targetPlayer, targetSlot)->player + (func_ov020_021ca8b8(targetPlayer, targetSlot)->index << 1);
                return Ov020_FitsSlotEquipTarget(&card, player, slot);
            }
        }
        break;
    }
    }
    return 0;
}
