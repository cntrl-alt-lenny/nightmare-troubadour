typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[3];
    u32 value;
} Ov020Effect;

extern int func_ov020_021ef2ec(Ov020Effect *effect, Ov020Effect *other);

int func_ov020_021eef38(u32 packed, u16 copy, int value) {
    Ov020Effect effect = {0};

    effect.id = packed;
    effect.player = (u16)((packed & 0x80000000) >> 31);
    effect.swapPlayer = (u16)((packed & 0x1000000) >> 24);
    effect.unk2_12 = (u16)((packed & 0xe00000) >> 21);
    effect.slot = (u16)((packed & 0x1f0000) >> 16);
    effect.event = (u16)((packed & 0x7e000000) >> 25);
    effect.copy = copy;
    effect.value = value;
    return func_ov020_021ef2ec(&effect, 0);
}
