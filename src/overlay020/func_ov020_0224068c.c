typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 player : 1;
    u32 slot : 5;
    u32 faceUp : 1;
    u32 position : 2;
    u32 card : 15;
    u32 copy : 8;
    u8 pad4[4];
    u8 count;
} Ov020Summon;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u8 pad4[8];
    int unkc;
} Unk_021ca8b8;

extern Ov020Summon data_ov020_0227f840;
extern int data_ov020_0227c770[];
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern int Ov020_CountFreeMonsterZones(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_0224068c(int player, int area, int index) {
    int requiredId = data_ov020_0227c770[data_ov020_0227f840.count];
    int mustFreeZone = 0;
    int i;
    int otherSlot;
    int nextId;
    int slot;

    if (requiredId != Ov020_GetRawCardIdAt(player, area, index)) {
        return 0;
    }
    if (Ov020_CountFreeMonsterZones(data_ov020_0227f840.player) == 0) {
        mustFreeZone = 1;
        for (i = data_ov020_0227f840.count + 1; i < 3; i++) {
            nextId = data_ov020_0227c770[i];
            for (otherSlot = 0; otherSlot <= 4; otherSlot++) {
                if (nextId == func_ov020_021ca8b8(data_ov020_0227f840.player, otherSlot)->id &&
                    Ov020_CanTribute(data_ov020_0227f840.player, data_ov020_0227f840.player, otherSlot) != 0 &&
                    func_ov020_021c3a58(data_ov020_0227f840.player, otherSlot) != 0) {
                    mustFreeZone = 0;
                    break;
                }
            }
        }
    }
    slot = area + index;
    if (slot <= 4) {
        if (Ov020_CanTribute(data_ov020_0227f840.player, player, slot) == 0) {
            return 0;
        }
        if (player != data_ov020_0227f840.player) {
            if (func_ov020_021ca8b8(player, slot)->unkc == 0) {
                return 0;
            }
        }
        if (mustFreeZone != 0) {
            if (player != data_ov020_0227f840.player || func_ov020_021c3a58(player, slot) == 0) {
                return 0;
            }
        }
        return 0x800;
    }
    if (mustFreeZone == 0 && player == data_ov020_0227f840.player && area == 0xb) {
        return 0x800;
    }
    return 0;
}
