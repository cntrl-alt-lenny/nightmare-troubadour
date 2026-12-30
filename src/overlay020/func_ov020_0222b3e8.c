typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u32 pad10;
    u32 unk14;
} Unk_021ca8b8;

typedef struct {
    u8 pad0[0xf9c];
    u32 unkF9C;
    int unkFA0;
} Unk_0228104c;

extern Unk_0228104c data_ov020_0228104c;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int Ov020_CountActiveMonstersIncludingBattle(int cardId);
extern int func_ov020_021c4b44(int cardId);
extern void func_ov020_021d3a50(int cardId);

int func_ov020_0222b3e8(void) {
    int fieldSpell = 0;
    int player;

    for (player = 0; player < 2; player++) {
        if (func_ov020_021ca8b8(player, 10)->id != 0 && func_ov020_021ca8b8(player, 10)->unkC != 0 &&
            ((func_ov020_021ca8b8(player, 10)->unk14 >> 1) & 1) == 0 &&
            (data_ov020_0228104c.unkF9C & (1 << (player * 16 + 10))) == 0) {
            fieldSpell = func_ov020_021ca8b8(player, 10)->id;
        }
    }
    if (fieldSpell == 0) {
        if (Ov020_CountActiveMonstersIncludingBattle(0x13a2) != 0) {
            fieldSpell = 0x10f4;
        }
    }
    if (data_ov020_0228104c.unkFA0 == func_ov020_021c4b44(fieldSpell)) {
        return 0;
    }
    func_ov020_021d3a50(fieldSpell);
    return 1;
}
