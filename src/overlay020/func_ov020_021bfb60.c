typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    int lifePoints;
    char pad4[0x294];
    Ov020CardWord deck[0x14d];
} Ov020Player;

typedef struct {
    int count;
    char pad4[0x7c8];
} Ov020Count;

extern Ov020Player data_ov020_0228104c[];
extern Ov020Count data_ov020_0228105c[];
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);

void func_ov020_021bfb60(int player, const Ov020CardWord *card) {
    func_ov020_021be670(&data_ov020_0228104c[player & 1].deck[data_ov020_0228105c[player & 1].count], card);
    data_ov020_0228105c[player & 1].count++;
}
