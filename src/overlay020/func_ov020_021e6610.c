typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 unk4;
    int unk8;
    int unkC;
    u32 unk10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CanTribute(int tributingPlayer, int player, int slot);
extern void func_ov020_021c73f0(int player, int slot, int *stats);
extern int Card_IsToken(int id);
extern int func_ov020_021c4a40(int a, int b, u32 c);

int func_ov020_021e6610(Ov020Effect *effect, int player, int slot) {
    int stats[6];

    if (Ov020_CanTribute(effect->player, player, slot) != 0) {
        if (effect->player == player || func_ov020_021ca8b8(player, slot)->unkC != 0) {
            func_ov020_021c73f0(player, slot, stats);
            switch (effect->id) {
            case 0x123b:
                if (stats[4] <= 1000 && stats[2] == 2) {
                    return 1;
                }
                return 0;
            case 0x14e4:
                return stats[1] == 1;
            case 0x14ee:
                return Card_IsToken(stats[0]) == 0;
            case 0x188c:
                if (stats[4] >= 2000 && stats[2] == 2) {
                    return 1;
                }
                return 0;
            case 0x188d:
                if (func_ov020_021c4a40(player, slot, 0x18c7) != 0) {
                    return 1;
                }
                switch (stats[2]) {
                case 3:
                case 4:
                case 5:
                case 6:
                    if (effect->unk8 & (1 << stats[2])) {
                        return 0;
                    }
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}
