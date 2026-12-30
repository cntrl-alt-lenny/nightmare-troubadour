typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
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

extern Ov020Node data_ov020_022821f4[];

extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0448(int player, int slot);
extern int Ov020_CountActiveCards(int id);
extern u32 Card_GetType(int id);
extern int func_0202b314(int id);

int func_ov020_021c06bc(int player, int slot, int keptOnly) {
    int controller;
    int baseController;
    int immunity;
    int index;
    Ov020Node *node;
    int source;
    int fromPlayer;
    int fromSlot;

    /* The result is not used in the original either. */
    Ov020_GetCardWord(player, 0, slot);
    controller = func_ov020_021ca8b8(player, slot)->player;
    baseController = controller;
    immunity = func_ov020_021c0448(player, slot);
    if (Ov020_CountActiveCards(0x1632) != 0) {
        return controller;
    }
    controller ^= func_ov020_021ca8b8(player, slot)->unk14 & 1;
    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        source = data_ov020_022821f4[index].unk0;
        node = &data_ov020_022821f4[index];
        index = node->unk6;
        switch (node->unk2) {
        case 1:
            if (keptOnly != 0) {
                break;
            }
        case 5:
            if ((immunity & 1) != 0 && Card_GetType(source) == 0x16) {
                break;
            }
            if (func_0202b314(source) == 1 && Ov020_CountActiveCards(0x148e) != 0) {
                break;
            }
            switch (source) {
            case 0x11cf:
            case 0x1227:
            case 0x12c3:
            case 0x12d1:
            case 0x12e2:
            case 0x12fc:
            case 0x1322:
            case 0x13ab:
            case 0x13b0:
            case 0x13ea:
            case 0x142a:
            case 0x1430:
            case 0x1466:
            case 0x14cd:
            case 0x14ce:
            case 0x1581:
                controller = node->unk4 & 1;
                break;
            case 0x1857:
                controller = baseController;
                break;
            }
            break;
        case 10:
            if (keptOnly != 0) {
                break;
            }
            fromPlayer = (u8)source;
            fromSlot = (u8)((u16)source >> 8);
            if (func_ov020_021ca8b8(fromPlayer, fromSlot)->id != 0 &&
                func_ov020_021ca8b8(fromPlayer, fromSlot)->unkC != 0 &&
                ((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 5) & 1) == 0) {
                if ((immunity & ((player != fromPlayer) + 1)) > 0) {
                    if (Card_GetType(func_ov020_021ca8b8(fromPlayer, fromSlot)->id) != 0x17) {
                        break;
                    }
                }
                switch (func_ov020_021ca8b8(fromPlayer, fromSlot)->id) {
                case 0x1322:
                case 0x1466:
                    baseController = fromPlayer;
                    controller = fromPlayer;
                    break;
                case 0x13ea:
                    baseController = func_ov020_021ca8b8(fromPlayer, fromSlot)->unk10;
                    controller = baseController;
                    break;
                }
            }
            break;
        }
    }
    return controller;
}
