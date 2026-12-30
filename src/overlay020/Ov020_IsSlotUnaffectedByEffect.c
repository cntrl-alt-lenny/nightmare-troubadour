typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 unk2_1 : 15;
} Ov020Effect;

extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov020_IsUnaffectedBySpell(int a, int b, int c);

int Ov020_IsSlotUnaffectedByEffect(Ov020Effect *effect, int player, int slot) {
    if (Card_GetType(effect->id) == 0x16 ||
            (slot >= 5 && slot < 10 && Card_IsMonster(effect->id) != 0)) {
        return Ov020_IsUnaffectedBySpell(player, slot, player != effect->player);
    }
    return 0;
}
