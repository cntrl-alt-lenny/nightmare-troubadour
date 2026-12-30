typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 unk2_6 : 10;
} Ov020Effect;

typedef struct {
    u8 pad0[0x4a0];
    int unk4a0;
} UnkState;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6C;
} Unk_02282a4c;

extern UnkState gOv020_Chain;
extern UnkCount gOv020_HandCounts[];
extern Unk_02282a4c data_ov020_02282a4c;
extern int Ov020_CountInGraveByExactId(int side, u32 id);
extern int Ov020_QueueEffectDraw(int player, int count);
extern void Ov020_RequestChooseHandCard(int player, int id);
extern void Ov020_QueueMoveCopyHandToDeck(int player, int handIndex, int unk);

int func_ov020_02215980(Ov020Effect *effect) {
    switch (gOv020_Chain.unk4a0) {
    case 0x80:
        Ov020_QueueEffectDraw(effect->player, Ov020_CountInGraveByExactId(effect->player, effect->id) + 1);
        return 0x7f;
    case 0x7f:
        if (gOv020_HandCounts[effect->player & 1].unk0 != 0) {
            Ov020_RequestChooseHandCard(effect->player, effect->id);
        }
        return 0x7e;
    case 0x7e:
        Ov020_QueueMoveCopyHandToDeck(effect->player, data_ov020_02282a4c.unk6C, 0);
        return 0;
    }
    return 0;
}
