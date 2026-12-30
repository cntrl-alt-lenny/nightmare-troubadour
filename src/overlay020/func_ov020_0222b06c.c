typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountFaceUpCards(int cardId);
extern void func_ov020_021ddc08(int player, u16 a, int b);
extern void func_ov020_021da788(int player, int slot, int bit, int enabled);
extern int func_ov020_021bdaa4(int player, int slot);
extern void func_ov020_021d3d54(int player, int slot, int value);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effectId, int value);

void func_ov020_0222b06c(int standbyPlayer, int skip) {
    int player, slot, enabled;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (func_ov020_021ca8b8(player, slot)->unk0 == 0x1009 &&
                    func_ov020_021ca8b8(player, slot)->unkC != 0) {
                if (Ov020_CountFaceUpCards(0xff9) != 0) {
                    enabled = ((func_ov020_021ca8b8(player, slot)->unk14 >> 5) & 1) == 0;
                    if (enabled && ((func_ov020_021ca8b8(player, slot)->unk14 >> 4) & 1) == 0) {
                        func_ov020_021ddc08(player, func_ov020_021ca8b8(player, slot)->unk0, slot);
                        func_ov020_021da788(player, slot, 4, 1);
                    }
                    if (player == standbyPlayer && func_ov020_021bdaa4(player, slot) < 4) {
                        func_ov020_021d3d54(player, slot, 1);
                        if (enabled && skip == 0) {
                            func_ov020_021ddc08(player, func_ov020_021ca8b8(player, slot)->unk0, slot);
                            Ov020_QueueAddSlotEffect(player, slot, 0x1009, 3, 0);
                        }
                    }
                } else {
                    func_ov020_021da788(player, slot, 4, 0);
                    Ov020_QueueRemoveSlotEffect(player, slot, 0x1009, 1);
                    func_ov020_021d3d54(player, slot, 0);
                }
            }
        }
    }
}
