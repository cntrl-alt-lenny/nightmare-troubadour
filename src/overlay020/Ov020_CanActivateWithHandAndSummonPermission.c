typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

extern UnkCount data_ov020_02281058[];
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);

int Ov020_CanActivateWithHandAndSummonPermission(Ov020Effect *effect, Ov020Effect *unusedContext) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, unusedContext) == 0) {
        return 0;
    }
    return data_ov020_02281058[effect->player & 1].count != 0;
}
