typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    int ids[3];
} Unk_0227e6e8;

extern Unk_0227e6e8 data_ov020_0227e6e8;
extern int Ov020_CountFreeMonsterZones(int player);
extern int Ov020_CountActiveCards(int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern int func_ov020_021c3a58(int player, int slot);

int func_ov020_0223d85c(int player) {
    int slot;
    int freeZones = Ov020_CountFreeMonsterZones(player);
    Unk_0227e6e8 required = data_ov020_0227e6e8;
    int i;

    if (Ov020_CountActiveCards(0x13f2) > 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        u32 id = required.ids[i];
        int found = 0;

        for (slot = 0; slot <= 4; slot++) {
            if (id == func_ov020_021ca8b8(player, slot)->unk0 && Ov020_CanTribute(player, player, slot)) {
                found = 1;
                if (func_ov020_021c3a58(player, slot)) {
                    freeZones++;
                }
            }
        }
        for (slot = 0; slot <= 4; slot++) {
            if (id == func_ov020_021ca8b8(1 - player, slot)->unk0 &&
                    Ov020_CanTribute(player, 1 - player, slot) &&
                    func_ov020_021ca8b8(1 - player, slot)->unkC) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return freeZones != 0;
}
