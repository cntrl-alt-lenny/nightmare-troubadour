typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u16 unk0;
    u16 unk2 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u16 targets[6];
    u32 unk14;
} Ov020Effect;

extern Ov020Node data_ov020_022821f4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void func_ov020_021d625c(int player, int slot, int unused);
extern u16 func_ov020_021bc854(int player, int slot, int sourceId, int requireActive);
extern u32 Card_GetType(int id);
extern void func_ov020_021d43d0(int player, int area, int copy);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);
extern int func_ov020_021e78d0(Ov020Effect *effect, int player, int slot);

int func_ov020_021d697c(int player, int slot) {
    u16 index;
    int found;
    Ov020Node *node;
    int source;
    int fromPlayer;
    int fromSlot;
    int id;

    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        func_ov020_021d625c(player, slot, 0);
    } else {
        found = func_ov020_021bc854(player, slot, 0x1660, 1);
        index = func_ov020_021ca8b8(player, slot)->unk12;
        while (index != 0) {
            source = data_ov020_022821f4[index].unk0;
            node = &data_ov020_022821f4[index];
            fromSlot = (u8)((u16)source >> 8);
            fromPlayer = (u8)source;
            index = node->unk6;
            if (node->unk2 >= 10) {
                id = func_ov020_021ca8b8(fromPlayer, fromSlot)->id;
                if (found != 0xffff && found != source &&
                    (Card_GetType(id) != 0x17 || node->unk2 != 10)) {
                    func_ov020_021d43d0(fromPlayer, fromSlot,
                                        func_ov020_021ca8b8(fromPlayer, fromSlot)->player +
                                        func_ov020_021ca8b8(fromPlayer, fromSlot)->index * 2);
                    func_ov020_021da788(fromPlayer, fromSlot, 6, 1);
                    Ov020_DestroySlotBySourceId(fromPlayer, fromSlot, (u8)found != fromPlayer, 0x1660);
                    return 1;
                }
                switch (node->unk2) {
                case 10:
                case 11: {
                    Ov020Effect effect = {0};

                    effect.id = id;
                    effect.player = fromPlayer;
                    effect.slot = fromSlot;
                    effect.category = 1;
                    effect.copy = func_ov020_021ca8b8(fromPlayer, fromSlot)->player +
                                  func_ov020_021ca8b8(fromPlayer, fromSlot)->index * 2;
                    if (func_ov020_021e78d0(&effect, player, slot) == 0) {
                        Ov020_DestroySlotBySourceId(fromPlayer, fromSlot, 0, 0);
                        return 1;
                    }
                    break;
                }
                }
            }
        }
    }
    return 0;
}
