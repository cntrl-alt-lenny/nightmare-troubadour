typedef unsigned char u8;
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
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 1;
    u32 unk0_14 : 8;
    u32 unk0_22 : 7;
    u32 unk0_29 : 3;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_Player data_ov020_0228105c[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountHandExceptSource(Ov020Effect *effect, int player);

int Ov020_CanActivateCardOfSanctity(Ov020Effect *effect) {
    int i;

    if (data_ov020_0228105c[effect->player & 1].unk0 < 2) {
        return 0;
    }
    for (i = 0; i <= 10; i++) {
        if (func_ov020_021ca8b8(effect->player, i)->unk0 != 0 &&
                effect->copy != func_ov020_021ca8b8(effect->player, i)->unk0_13 +
                        func_ov020_021ca8b8(effect->player, i)->unk0_22 * 2) {
            return 1;
        }
    }
    return Ov020_CountHandExceptSource(effect, effect->player) != 0 ? 1 : 0;
}
