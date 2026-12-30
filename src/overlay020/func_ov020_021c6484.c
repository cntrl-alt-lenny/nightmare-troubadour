typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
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
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetType(int id);

int func_ov020_021c6484(int player, int slot, int *serialOut) {
    int id;
    int i;
    int side;
    u16 index;
    u32 serial;
    int attribute;
    int fromPlayer;
    int fromSlot;
    int immunity;

    serial = 0;
    id = func_ov020_021ca8b8(player, slot)->id;
    immunity = func_ov020_021c0448(player, slot);
    if (serialOut) {
        *serialOut = 0;
    }
    if (id == 0) {
        return 0;
    }
    attribute = Card_GetAttribute(id);
    if (slot >= 5) {
        return attribute;
    }
    if (func_ov020_021ca8b8(player, slot)->unkC == 0) {
        return attribute;
    }
    for (side = 0; side < 2; side++) {
        for (i = 5; i < 10; i++) {
            if (func_ov020_021ca8b8(side, i)->id == 0x171f &&
                (~((func_ov020_021ca8b8(side, i)->unk14 >> 1) & 1) &
                 (func_ov020_021ca8b8(side, i)->unkC &
                  ~((func_ov020_021ca8b8(side, i)->unk14 >> 5) & 1))) &&
                func_ov020_021ca8b8(side, i)->unk4 > serial &&
                func_ov020_021ca8b8(side, i)->unk10 != 0) {
                serial = func_ov020_021ca8b8(side, i)->unk4;
                attribute = func_ov020_021ca8b8(side, i)->unk10;
            }
        }
    }
    index = func_ov020_021ca8b8(player, slot)->unk12;
    while (index != 0) {
        int source = data_ov020_022821f4[index].unk0;
        Ov020Node *node = &data_ov020_022821f4[index];

        fromPlayer = (u8)source;
        fromSlot = (u8)((u16)source >> 8);
        index = node->unk6;
        switch (node->unk2) {
        case 5:
            switch (source) {
            case 0x1472:
                if (serial == 0) {
                    switch (id) {
                    case 0x1472:
                        attribute = 5;
                        break;
                    case 0x1636:
                        attribute = 3;
                        break;
                    }
                }
                break;
            }
            break;
        case 10:
            if (func_ov020_021ca8b8(fromPlayer, fromSlot)->id != 0 &&
                (~((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 1) & 1) &
                 (func_ov020_021ca8b8(fromPlayer, fromSlot)->unkC &
                  ~((func_ov020_021ca8b8(fromPlayer, fromSlot)->unk14 >> 5) & 1))) &&
                func_ov020_021ca8b8(fromPlayer, fromSlot)->unk4 > serial) {
                if ((immunity & ((player != fromPlayer) + 1)) <= 0 ||
                    Card_GetType(func_ov020_021ca8b8(fromPlayer, fromSlot)->id) == 0x17) {
                    if (func_ov020_021ca8b8(fromPlayer, fromSlot)->id == 0x145b) {
                        serial = func_ov020_021ca8b8(fromPlayer, fromSlot)->unk4;
                        attribute = func_ov020_021ca8b8(fromPlayer, fromSlot)->unk10;
                    }
                }
            }
            break;
        }
    }
    if (serialOut) {
        *serialOut = serial;
    }
    return attribute;
}
