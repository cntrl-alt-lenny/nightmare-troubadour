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
    int resolveResult;
} UnkState;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u32 handCount;
    u8 pad4[0x7c8];
} UnkCount;

typedef struct {
    u8 pad0[0xc];
    u32 handCount;
    u8 pad10[0x148];
    UnkCard hand[0x19d];
} UnkPlayer;

typedef struct {
    u8 pad0[0x6c];
    u16 replyValues[2];
} Unk_02282a4c;

extern UnkState data_ov020_02280274;
extern UnkCount data_ov020_02281058[];
extern UnkPlayer data_ov020_0228104c[];
extern Unk_02282a4c data_ov020_02282a4c;

extern int Card_IsSpirit(int id);
extern void func_ov020_02238e74(int player, int effectId, int value);
extern void func_ov020_021d5394(int player, int handIndex, int opposing);
extern void Ov020_QueueSetHandOpen(int player, int open);
extern void func_ov020_021b8a00(int player, int text);

int Ov020_ResolveFengshengMirror(Ov020Effect *effect) {
    u32 i;
    u32 count;

    switch (data_ov020_02280274.resolveResult) {
    case 0x80:
        count = data_ov020_02281058[(1 - effect->player) & 1].handCount;
        if (count == 0) {
            return 0;
        }
        for (i = 0; i < count; i++) {
            if (Card_IsSpirit(data_ov020_0228104c[(1 - effect->player) & 1].hand[i].id) != 0) {
                func_ov020_02238e74(effect->player, effect->id, 1);
                return 0x7f;
            }
            count = data_ov020_0228104c[(1 - effect->player) & 1].handCount;
        }
        return 0x64;
    case 0x7f:
        func_ov020_021d5394(1 - effect->player, data_ov020_02282a4c.replyValues[0], 1);
        return 0;
    case 0x64:
        Ov020_QueueSetHandOpen(1 - effect->player, 1);
        func_ov020_021b8a00(effect->player, 0x11);
        return 0x63;
    case 0x63:
        Ov020_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
