typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern void Ov020_ClearSlotEffectChain(Unk_021ca8b8 *slot);
extern void Ov020_ClearDuelBytes(void *dst, int size);

void func_ov020_021c4ff4(Unk_021ca8b8 *slot) {
    Ov020_ClearSlotEffectChain(slot);
    Ov020_ClearDuelBytes(slot, sizeof(Unk_021ca8b8));
}
