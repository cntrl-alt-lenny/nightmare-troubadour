typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 amount : 16;
    u32 source : 1;
    u32 slot : 4;
    u32 target : 1;
    u32 targetSlot : 4;
    u32 direct : 1;
    u32 pad27 : 5;
} DamageEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u8 pad4[0x14 - 0x4];
    DamageEvent damage;
} Ov020Effect;

extern int func_ov020_021c9d34(int player);

int Ov020_CanActivateInfernoTempest(Ov020Effect *effect) {
    if (effect->event == 0xf) {
        DamageEvent *damage = &effect->damage;

        if (damage->target != effect->player) {
            return 0;
        }
        if (damage->amount < 3000) {
            return 0;
        }
        return func_ov020_021c9d34(effect->player) != 0;
    }
    return 0;
}
