#include "../game/ov020_player_fields.h"
#include "../game/ov020_effect.h"

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);

int Ov020_CanActivateDimensionhole(Ov020Effect *effect, Ov020Effect *unusedContext) {
    int value;
    u32 location;
    int player;
    int area;
    u16 index;

    if (effect->category != 2) {
        return 0;
    }
    value = Ov020_GetSlotEffectValue(effect->player, 0xb, effect->id);
    if (value >= 0) {
        location = Ov020_FindCard((u8)value);
        player = (u8)location;
        area = (u8)((u16)location >> 8);
        index = location >> 16;
        if (area == 0xf) {
            if ((u8)data_ov020_0227f378[player & 1].values[index] == 0x40) {
                return 1;
            }
        }
    }
    return 0;
}
