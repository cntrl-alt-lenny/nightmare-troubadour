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

extern u16 Ov020_GetCaptureSource(int player, int slot);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId);

void func_ov020_021d617c(int player, int slot) {
    int source = Ov020_GetCaptureSource(player, slot);

    if (source == 0xffff) {
        return;
    }
    Ov020_DestroySlotBySourceId(source & 0xff, (source >> 8) & 0xff, 1,
            func_ov020_021ca8b8(player, slot)->unk0);
}
