typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Unk_021ca8b8;

extern Unk_021ca8b8 *Ov020_GetSlot(int player, int slot);
extern void Ov020_UnlinkViserDesOnControlChange(u16 a, u16 b);
extern void Ov020_TriggerControlChangeEffects(u16 a, u16 b);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueSwapSlots(int player, u16 first, u16 second) {
    u16 firstId = Ov020_GetSlot(first & 0xff, (first >> 8) & 0xff)->id;
    u16 secondId = Ov020_GetSlot(second & 0xff, (second >> 8) & 0xff)->id;

    if (firstId == 0 || secondId == 0) {
        return;
    }
    Ov020_UnlinkViserDesOnControlChange(first, second);
    Ov020_UnlinkViserDesOnControlChange(second, first);
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3d), first, second, 0);
    Ov020_TriggerControlChangeEffects(first, second);
    Ov020_TriggerControlChangeEffects(second, first);
}
