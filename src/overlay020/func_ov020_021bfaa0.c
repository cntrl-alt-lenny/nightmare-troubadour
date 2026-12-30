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
extern unsigned int Ov020_Random(unsigned int upperBound);
extern void func_ov020_021be64c(Ov020CardWord *a, Ov020CardWord *b);

void func_ov020_021bfaa0(int player) {
    int i;

    for (i = data_ov020_0228105c[player & 1].count - 1; i >= 0; i--) {
        int other = Ov020_Random(i + 1);
        func_ov020_021be64c(&data_ov020_0228104c[player & 1].deck[i],
                            &data_ov020_0228104c[player & 1].deck[other]);
    }
}
