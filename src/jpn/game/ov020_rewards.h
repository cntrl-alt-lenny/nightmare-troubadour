/* region_sync: this region's own header
 * The result rows share the dialogue's offset 0x80. The array
 * keeps its EUR name unk84. The amount at 0x48 has not moved. */
#ifndef GAME_OV020_REWARDS_H_
#define GAME_OV020_REWARDS_H_

/* Result mode reuses the dialogue. The last 16 entries cache the rows in BG2. */
typedef struct Ov020Rewards {
    int active, mode;
    int unk8;
    char padC[0x10];
    int unk1c, unk20, unk24;
    char pad28[8];
    int unk30, unk34;
    int fade, unk3c;
    int unk40, unk44, unk48;
    int unk4c, unk50, unk54, total, unk5c;
    char pad60[0x20];
    unsigned short unk84[0x70];
    char pad164[0x10];
} Ov020Rewards;

#endif /* GAME_OV020_REWARDS_H_ */
