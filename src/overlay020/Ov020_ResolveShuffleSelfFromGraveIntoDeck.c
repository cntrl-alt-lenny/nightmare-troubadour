typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
} Ov020Effect;

extern void func_ov020_021d53cc(int player, int copy, int flag);
extern void Ov020_QueueDeckShuffle(int player);

int Ov020_ResolveShuffleSelfFromGraveIntoDeck(Ov020Effect *effect) {
    func_ov020_021d53cc(effect->player, effect->copy, 1);
    Ov020_QueueDeckShuffle(effect->player);
    return 0;
}
