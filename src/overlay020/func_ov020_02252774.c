typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 swapPlayer : 1;
    u16 startOK : 1;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_EffectFitsSlot(Ov020Effect *effect, int player, int slot);

int func_ov020_02252774(Ov020Effect *effect) {
    int i;

    for (i = 0; i <= 4; i++) {
        if (func_ov020_021ca8b8(effect->player, i)->id != 0) {
            int player = effect->player;

            if (player != func_ov020_021ca8b8(player, i)->player) {
                if (Ov020_EffectFitsSlot(effect, player, i) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
