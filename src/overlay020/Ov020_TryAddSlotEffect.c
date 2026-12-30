typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

int Ov020_TryAddSlotEffect(Ov020Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value) {
    if (Ov020_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x35), (u16)(slot | (kindAndParameter << 4)),
            keyOrSource, value);
    return 1;
}
