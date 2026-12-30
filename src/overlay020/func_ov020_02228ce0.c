typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 effectId;
    u16 kind : 4;
    u16 unk2_4 : 12;
    u16 value;
    u16 next;
} Ov020Node;

typedef struct {
    u8 pad0[0x9b0];
    int unk9B0;
} Unk_0228204c;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 chain;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_0228204c data_ov020_0228204c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_02228dc8(Ov020Node *node, void *context);
extern Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, void *), void *context);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

int func_ov020_02228ce0(void) {
    int player;
    int slot;
    int pass;

    for (pass = 0; pass < 2; pass++) {
        player = data_ov020_0228204c.unk9B0 ^ pass;
        for (slot = 0; slot <= 4; slot++) {
            int id = func_ov020_021ca8b8(player, slot)->unk0;

            if (id == 0x1596 || id == 0x1598) {
                if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
                    if (Ov020_FindSlotNodeWhere(player, slot, func_ov020_02228dc8, 0) != 0) {
                        Ov020_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
