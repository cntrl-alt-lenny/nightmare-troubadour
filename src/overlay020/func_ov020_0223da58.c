typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 1;
    u32 unk0_1 : 8;
    u32 unk0_9 : 15;
    u32 unk0_24 : 8;
} Ov020Summon;

extern Ov020Summon data_ov020_0227f840;
extern int func_ov020_02240cc4(int player, int area, int index);

int func_ov020_0223da58(int player, int id) {
    int side;
    int slot;

    data_ov020_0227f840.unk0_0 = player;
    data_ov020_0227f840.unk0_9 = id;
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (func_ov020_02240cc4(side, slot, 0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
