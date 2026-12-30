#ifndef GAME_OV020_AI_STATE_H_
#define GAME_OV020_AI_STATE_H_

/* The same workspace serves turn decisions, card selection and trial attacks. */
typedef struct {
    char unk00[0x218];
} Ov020AiState;

#endif /* GAME_OV020_AI_STATE_H_ */
