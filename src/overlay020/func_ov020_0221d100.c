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
} Ov020Effect;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

extern int gOv020_PlayerTypes[];
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_ov020_0224e4dc(Ov020Effect *effect, Ov020Effect *previous, int card);
extern int Ov020_ChoosePlayerFieldTarget(Ov020Effect *effect, Ov020Effect *previous);

int func_ov020_0221d100(Ov020Effect *effect, Ov020Effect *previous) {
    int card = effect->id;

    if (card != func_ov020_021ca8b8(effect->player, effect->slot)->unk0) {
        return -1;
    }
    if (gOv020_PlayerTypes[effect->player] == 1) {
        return func_ov020_0224e4dc(effect, previous, card);
    }
    return Ov020_ChoosePlayerFieldTarget(effect, previous);
}
