typedef unsigned short u16;

typedef struct Ov020Effect {
    u16 id;
    u16 unk2;
    u16 unk4;
    u16 unk6 : 3;
    u16 unk6_3 : 13;
} Ov020Effect;

extern int Ov020_FitsSlotFaceUpMonsterForMassDestruction(Ov020Effect *effect, int player, int slot);
extern int func_ov020_021e6610(Ov020Effect *effect, int player, int slot);

int Ov020_FitsSlotBurstBreath(Ov020Effect *self, int player, int slot) {
    if (self->unk6 != 0) {
        return Ov020_FitsSlotFaceUpMonsterForMassDestruction(self, player, slot);
    }
    return func_ov020_021e6610(self, player, slot);
}
