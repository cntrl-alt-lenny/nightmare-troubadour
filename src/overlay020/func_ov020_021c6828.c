typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
    u32 unk4;
    u32 pad8;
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

extern Ov020Node data_ov020_022821f4[];

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0448(int player, int slot);
extern u32 Card_GetType(int id);
extern int func_ov020_021c4a40(int a, int b, u32 c);
extern int Ov020_SlotHasEffectValue(int player, int slot, int effectId, int value);

int func_ov020_021c6828(int player, int slot, int exclude) {
    int index;
    int fromPlayer;
    int fromSlot;
    int i;
    int side;
    int latest;
    int result;
    int id;
    int immunity;
    int kind;
    Ov020Node *node;
    int source;

    latest = 0;
    id = func_ov020_021ca8b8(player, slot)->id;
    immunity = func_ov020_021c0448(player, slot);
    if (id == 0) {
        return 0;
    }
    result = Card_GetType(id);
    if (slot >= 5) {
        return (u16)result;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return (u16)result;
    }
    for (side = 0; side < 2; side++) {
        for (i = 0; i < 5; i++) {
            if (func_ov020_021c4a40(side, i, 0x12a1) != 0 &&
                Ov020_SlotHasEffectValue(side, i, 0x12a1, player) != 0 &&
                func_ov020_021ca8b8(side, i)->unk4 > latest &&
                exclude != func_ov020_021ca8b8(side, i)->unk4) {
                latest = func_ov020_021ca8b8(side, i)->unk4;
                result = 10;
            }
            if (func_ov020_021c4a40(side, i + 5, 0x1357) != 0 &&
                func_ov020_021ca8b8(side, i + 5)->unk4 > latest &&
                exclude != func_ov020_021ca8b8(side, i + 5)->unk4 &&
                func_ov020_021ca8b8(side, i + 5)->unk10 != 0) {
                latest = func_ov020_021ca8b8(side, i + 5)->unk4;
                result = func_ov020_021ca8b8(side, i + 5)->unk10;
            }
        }
    }
    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        node = &data_ov020_022821f4[index];
        source = node->unk0;
        kind = node->unk2;
        fromPlayer = (u8)source;
        fromSlot = (u8)((u16)source >> 8);
        index = node->unk6;
        switch (kind) {
        case 1:
        case 2:
        case 3:
        case 4:
            switch (source) {
            case 0x15ae:
                if (node->unk4 > latest) {
                    latest = node->unk4;
                    result = 1;
                }
                break;
            }
            break;
        case 5:
            switch (source) {
            case 0x1472:
                if (latest == 0) {
                    switch (id) {
                    case 0x1472:
                        result = 20;
                        break;
                    case 0x1636:
                        result = 14;
                        break;
                    }
                }
                break;
            }
            break;
        case 10:
            if (func_ov020_021ca8b8(fromPlayer, fromSlot)->id != 0 &&
                (func_ov020_021ca8b8(fromPlayer, fromSlot)->unkC &
                 ~((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 5) & 1) &
                 ~((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 1) & 1)) != 0 &&
                func_ov020_021ca8b8(fromPlayer, fromSlot)->unk4 > latest &&
                exclude != func_ov020_021ca8b8(fromPlayer, fromSlot)->unk4) {
                if ((immunity & ((player != fromPlayer) + 1)) > 0) {
                    if (Card_GetType(func_ov020_021ca8b8(fromPlayer, fromSlot)->id) != 0x17) {
                        break;
                    }
                }
                switch (func_ov020_021ca8b8(fromPlayer, fromSlot)->id) {
                case 0x149f:
                    latest = func_ov020_021ca8b8(fromPlayer, fromSlot)->unk4;
                    result = 1;
                    break;
                }
            }
            break;
        }
    }
    return (u16)result;
}
