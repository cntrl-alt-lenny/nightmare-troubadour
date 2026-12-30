#ifndef GAME_OV020_REWARDS_H_
#define GAME_OV020_REWARDS_H_

/* Result mode reuses the dialogue. The last 16 entries cache the rows in BG2. */
typedef struct Ov020Rewards {
    int active, mode;
    char unk08[0x30];
    int fade, unk3c;
    char unk40[12];
    int unk4c, unk50, unk54, total, unk5c;
    char unk60[0x114];
} Ov020Rewards;

#endif /* GAME_OV020_REWARDS_H_ */
