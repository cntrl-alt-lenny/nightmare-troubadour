#ifndef GAME_OV020_REWARDS_H_
#define GAME_OV020_REWARDS_H_

enum {
    RESULT_PLAYER_EXP = 1, RESULT_SPIRIT_EXP = 2,
    RESULT_NEW_BONUSES = 116, RESULT_POINTS = 117,
    RESULT_CONTINUATION = 0x8000, RESULT_CACHE_START = 96,
    RESULT_WINDOW_HEIGHT = 104, RESULT_ROW_HEIGHT = 16
};

/* Result mode reuses the dialogue. The last 16 entries cache the rows in BG2. */
typedef struct Ov020Rewards {
    char unk00[0x174];
} Ov020Rewards;

#endif /* GAME_OV020_REWARDS_H_ */
