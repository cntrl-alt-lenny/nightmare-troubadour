typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
} Ov020Effect;

typedef struct {
    u32 unk0;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int Ov020_CountActiveCards(int id);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateAbyssSoldier(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;

    if (Ov020_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (Ov020_CountActiveCards(0x1332) > 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov020_02281058[effect->player & 1].unk0) {
        do {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov020_0228104c[effect->player & 1].unkC);
    }
    return 0;
}
