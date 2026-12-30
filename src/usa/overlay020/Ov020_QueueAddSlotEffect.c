#include "../game/ov020_effect_steps.h"

typedef unsigned short u16;

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov020_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kind, u16 value) {
    Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x35), (u16)(slot | (kind << 4)), effectKey, value);
}
