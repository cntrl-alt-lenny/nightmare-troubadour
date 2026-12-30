typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 amount : 16;
    u32 source : 1;
    u32 unk0_17 : 4;
    u32 target : 1;
    u32 unk0_22 : 10;
} DamageEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u8 pad4[0x14 - 0x4];
    DamageEvent damage;
} Ov020Effect;

int Ov020_CanActivateNutrientZ(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous != 0 && previous->id != effect->id) {
        return 0;
    }
    if (effect->event == 0xe) {
        DamageEvent *damage = &effect->damage;

        if (damage->source != 1 - effect->player) {
            return 0;
        }
        if (damage->target != effect->player) {
            return 0;
        }
        return damage->amount >= 2000;
    }
    return 0;
}
