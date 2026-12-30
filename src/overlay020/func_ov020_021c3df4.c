typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    int player;
    int other;
    char pad8[0x98];
    Ov020CardWord unkA0;
    char padA4[0x14];
    Ov020CardWord unkB8;
} Ov020Battle;

typedef struct {
    char pad0[0xf98];
    u32 unkF98;
} Ov020Duel;

extern Ov020Duel data_ov020_0228104c;
extern Ov020Battle gOv020_Battle;
extern int Ov020_CountMonsters(int player);

int func_ov020_021c3df4(int player) {
    int count = Ov020_CountMonsters(player);

    if (!(data_ov020_0228104c.unkF98 & 1)) {
        return count;
    }
    if (player == gOv020_Battle.player && gOv020_Battle.unkA0.id != 0) {
        count++;
    }
    if (player != gOv020_Battle.other) {
        return count;
    }
    if (gOv020_Battle.unkB8.id != 0) {
        count++;
    }
    return count;
}
