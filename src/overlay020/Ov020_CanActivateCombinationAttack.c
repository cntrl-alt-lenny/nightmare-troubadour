typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
} Ov020Effect;

typedef struct {
    u8 pad0[0x9b8];
    int unk9B8;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateCombinationAttack(Ov020Effect *effect, Ov020Effect *context) {
    if (data_ov020_0228204c.unk9B8 != 3) {
        return 0;
    }
    return Ov020_CanActivateSpecialSummonWithFreeZone(effect, context);
}
