typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 unk0_15 : 17;
} Ov020SummonEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u8 pad4[0x14 - 0x4];
    Ov020SummonEvent summon;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_021c0274(int player, int slot);

int Ov020_CanActivateShadowOfEyes(Ov020Effect *effect) {
    if (effect->event == 8 || effect->event == 9) {
        Ov020SummonEvent *summon = &effect->summon;
        int player = summon->player;
        int slot = summon->slot;

        if (!summon->position) {
            return 0;
        }
        if (summon->faceUp) {
            return 0;
        }
        if (player == effect->player) {
            return 0;
        }
        if (!func_ov020_021ca8b8(player, slot)->id) {
            return 0;
        }
        if (!func_ov020_021ca8b8(player, slot)->unk8) {
            return 0;
        }
        if (func_ov020_021ca8b8(player, slot)->unkC) {
            return 0;
        }
        return func_ov020_021c0274(player, slot) ? 2 : 0;
    }
    return 0;
}
