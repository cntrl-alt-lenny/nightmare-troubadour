typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value);

int Ov020_ResolveZeroAttackerAttack(Ov020Effect *effect) {
    if (Ov020_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov020_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (func_ov020_021ca8b8(player, slot)->unkC != 0) {
            Ov020_QueueAddSlotEffect(player, slot, 0x1119, 4, 0);
        }
    }
    return 0;
}
