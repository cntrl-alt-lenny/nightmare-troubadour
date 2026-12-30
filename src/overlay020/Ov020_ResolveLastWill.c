typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 category : 2;
    u16 unk2_14 : 2;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int resolveResult;
} UnkState;

extern UnkState data_ov020_02280274;
extern void Ov020_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void func_ov020_021b8a00(int player, int text);
extern void Ov020_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov020_ResolveSummonFilteredDeckChoice(Ov020Effect *effect, Ov020Effect *unusedPrevious);

int Ov020_ResolveLastWill(Ov020Effect *effect, Ov020Effect *previous) {
    if (effect->category != 2) {
        Ov020_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
        func_ov020_021b8a00(effect->player, 0xa2);
        return 0;
    }
    if (data_ov020_02280274.resolveResult == 0x80) {
        Ov020_QueueRemoveSlotEffect(effect->player, 0xb, effect->id, 0);
    }
    return Ov020_ResolveSummonFilteredDeckChoice(effect, previous);
}
