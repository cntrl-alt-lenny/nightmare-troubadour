typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int Ov020_CountMonstersInGrave(int player);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c6c60(int player, int slot);

int Ov020_AiRepliesWithSkullLair(Ov020Effect *effect) {
    int graveMonsters = Ov020_CountMonstersInGrave(effect->player);
    int slot;

    if (graveMonsters != 0) {
        for (slot = 0; slot < 5; slot++) {
            int id = func_ov020_021ca8b8(1 - effect->player, slot)->unk0;

            if (func_ov020_021ca8b8(1 - effect->player, slot)->unkC != 0 && id != 0) {
                int level = func_ov020_021c6c60(1 - effect->player, slot);

                if (level != 0 && level <= graveMonsters) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
