typedef unsigned short u16;

typedef struct {
    u16 effectId;
    u16 kind : 4;
    u16 unk2_4 : 12;
    u16 value;
    u16 next;
} Ov020Node;

extern Ov020Node *Ov020_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov020Node *, void *), void *context);
extern int Ov020_KeepLowestSteelScorpionValue(Ov020Node *node, void *context);

/* The start value 0x10000 is cut to 0 if no node lowers it. */
int func_ov020_021bda38(int player, int slot) {
    int lowest = 0x10000;

    Ov020_FindSlotNodeWhere(player, slot, Ov020_KeepLowestSteelScorpionValue, &lowest);
    return lowest & 0xffff;
}
