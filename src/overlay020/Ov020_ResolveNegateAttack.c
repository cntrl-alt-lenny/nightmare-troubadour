typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

extern int Ov020_IsTargetStillThere(Ov020Effect *effect, int index, int *location);
extern u16 Ov020_GetTargetSlot(Ov020Effect *effect, int index);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int Ov020_ResolveNegateAttack(Ov020Effect *effect) {
    int target;
    int player, slot;

    if (Ov020_IsTargetStillThere(effect, 0, 0)) {
        target = Ov020_GetTargetSlot(effect, 0);
        player = (u8)target;
        slot = (u8)((u16)target >> 8);
        Ov020_QueueCommand((player != 0 ? 0x8000 : 0) | 0x1a, slot, 1, 0);
        Ov020_QueueCommand((effect->player != 0 ? 0x8000 : 0) | 0x1b, 0, 0, 0);
    }
    return 0;
}
