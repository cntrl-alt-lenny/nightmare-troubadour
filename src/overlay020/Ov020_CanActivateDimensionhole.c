typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    u16 unk0[0x7cc / 2];
} Unk_02281758;

extern int Ov020_GetSlotEffectValue(int player, int slot, int effectId);
extern u32 Ov020_FindCard(u32 copy);
extern Unk_02281758 data_ov020_02281758[];

int Ov020_CanActivateDimensionhole(Ov020Effect *effect) {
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
            if ((u8)data_ov020_02281758[player & 1].unk0[index] == 0x40) {
                return 1;
            }
        }
    }
    return 0;
}
