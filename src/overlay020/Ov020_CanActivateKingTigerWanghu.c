typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 unk0_13 : 19;
} Ov020EventDetail;

typedef struct {
    u8 pad0[0x14];
    Ov020EventDetail detail;
} Ov020Effect;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_GetSlotAttack(int player, int slot);

int Ov020_CanActivateKingTigerWanghu(Ov020Effect *effect) {
    Ov020EventDetail *detail = &effect->detail;

    if (func_ov020_021ca8b8(detail->player, detail->slot)->id == 0) {
        return 0;
    }
    if (func_ov020_021ca8b8(detail->player, detail->slot)->unkC == 0) {
        return 0;
    }
    return Ov020_GetSlotAttack(detail->player, detail->slot) <= 0x578;
}
