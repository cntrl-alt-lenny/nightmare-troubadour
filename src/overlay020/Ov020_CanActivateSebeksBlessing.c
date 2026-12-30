typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 damage;
    u16 unk2;
} Ov020DamageEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u8 pad4[0x14 - 0x4];
    Ov020DamageEvent damage;
} Ov020Effect;

typedef struct {
    int player;
    int unk4;
    int direct;
    u8 padC[0x1c - 0xc];
    int slot;
} Ov020Battle;

extern int func_ov020_021c0274(int player, int slot);
extern Ov020Battle gOv020_Battle;

int Ov020_CanActivateSebeksBlessing(Ov020Effect *effect) {
    Ov020DamageEvent *event = &effect->damage;

    if (effect->event != 0xf) {
        return 0;
    }
    if (gOv020_Battle.player != effect->player) {
        return 0;
    }
    if (gOv020_Battle.direct == 0) {
        return 0;
    }
    if (func_ov020_021c0274(gOv020_Battle.player, gOv020_Battle.slot) == 0) {
        return 0;
    }
    return event->damage != 0;
}
