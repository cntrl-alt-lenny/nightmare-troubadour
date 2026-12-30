typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4ac];
    int unk4ac;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkState gOv020_Chain;
extern UnkCount gOv020_HandCounts[];
extern int Ov020_RemoveSlotsFromPlay(Ov020Effect *effect, int mask, int flags);
extern void Ov020_QueueRemoveHandCardAndCheckPenalty(int player, int handIndex);

int Ov020_StartCardOfSanctity(Ov020Effect *effect) {
    switch (gOv020_Chain.unk4ac) {
    case 0:
        Ov020_RemoveSlotsFromPlay(effect, ~(1 << (effect->slot + (effect->player << 4))) & (0xffff << (effect->player << 4)), 0);
        gOv020_Chain.unk4ac++;
        return 0;
    case 1:
        if (gOv020_HandCounts[effect->player & 1].unk0 == 0) {
            gOv020_Chain.unk4ac++;
            return 0;
        }
        Ov020_QueueRemoveHandCardAndCheckPenalty(effect->player, 0);
        return 0;
    }
    return 1;
}
