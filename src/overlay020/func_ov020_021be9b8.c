typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 unk12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
/* Empty parameter list: the definition names three parameters, but this caller passes a fourth (5). */
extern int func_ov020_021bc208(int player, int slot, int effectId, int value);
extern int Card_IsEffectMonster(int id);

int func_ov020_021be9b8(int player, int slot) {
    int id = func_ov020_021ca8b8(player, slot)->unk0;

    if (id == 0x1636 || id == 0x172f || id == 0x1809) {
        return func_ov020_021bc208(player, slot, 0x1472, 5);
    }
    return Card_IsEffectMonster(id);
}
