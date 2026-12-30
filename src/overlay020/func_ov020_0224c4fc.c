typedef unsigned char u8;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
} Ov020Effect;

extern int Ov020_GetCopyCardId(int idx);
extern int Card_GetAttack(int id);

int func_ov020_0224c4fc(Ov020Effect *effect) {
    return Card_GetAttack(Ov020_GetCopyCardId(effect->unk14)) >= 1200;
}
