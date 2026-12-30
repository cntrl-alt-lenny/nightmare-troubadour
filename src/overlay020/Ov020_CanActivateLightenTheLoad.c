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
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b8];
    int unk9b8;
} Unk_0228204c;

typedef struct {
    u32 count;
    u8 pad4[0x7cc - 0x4];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 unkC;
    u8 pad10[0x7cc - 0x10];
} UnkPlayer;

extern Unk_0228204c data_ov020_0228204c;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];

extern int Ov020_CanActivateOncePerTurn(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_021c45c8(int player, int cardId);
extern int Ov020_CountListableCards(int player, int card, int filter);

int Ov020_CanActivateLightenTheLoad(Ov020Effect *effect, Ov020Effect *context) {
    u32 i;

    if (Ov020_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (data_ov020_0228204c.unk9b8 != 0 && func_ov020_021c45c8(1 - effect->player, 0x178b) != 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov020_02281058[effect->player & 1].count) {
        do {
            if (Ov020_CountListableCards(effect->player, effect->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov020_0228104c[effect->player & 1].unkC);
    }
    return 0;
}
