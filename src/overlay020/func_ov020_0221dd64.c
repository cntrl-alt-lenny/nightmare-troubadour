typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
    u16 unk4_0 : 13;
    u16 targetCount : 3;
    u16 choiceCount : 3;
    u16 unk6_3 : 13;
    u16 targets[6];
} Ov020Effect;

typedef struct {
    u8 pad0[0x4b0];
    int unk4b0;
} UnkState;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern Unk_02282a4c data_ov020_02282a4c;
extern void Ov020_RequestTributeChoice(int player, u16 excludedLocation, int options);
extern int Ov020_GetSlotAttack(int player, int slot);
extern int Ov020_TributeOwnSlot(int player, int slot);
extern void Ov020_AppendEffectChoice(Ov020Effect *effect, u16 value);

int func_ov020_0221dd64(Ov020Effect *effect) {
    int player;
    int slot;
    int attack;

    switch (data_ov020_02280274.unk4b0) {
    case 0:
        Ov020_RequestTributeChoice(effect->player, 0xffff, 0);
        data_ov020_02280274.unk4b0++;
        return 0;
    case 1:
        player = (u8)data_ov020_02282a4c.unk6c;
        slot = (u8)(data_ov020_02282a4c.unk6c >> 8);
        attack = Ov020_GetSlotAttack(player, slot) + 1;
        Ov020_TributeOwnSlot(player, slot);
        effect->choiceCount = effect->targetCount = 0;
        Ov020_AppendEffectChoice(effect, attack >> 1);
        return 1;
    }
    return 0;
}
