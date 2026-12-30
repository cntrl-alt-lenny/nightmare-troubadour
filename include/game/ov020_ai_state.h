#ifndef GAME_OV020_AI_STATE_H_
#define GAME_OV020_AI_STATE_H_

/* The same workspace serves turn decisions, card selection and trial attacks. */
typedef struct {
    int player;
    char unk04[0x8];
    int unkC;
    char unk10[0x1e8];
    int direct;                 /* 0x1f8 */
    char unk1fc[0x8];
    int targetSlot;
    char unk208[0x10];
} Ov020AiState;

#endif /* GAME_OV020_AI_STATE_H_ */
