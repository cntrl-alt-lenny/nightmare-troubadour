typedef unsigned char u8;

typedef struct {
    u8 unk0[8];
} Ov020AiRule;

extern Ov020AiRule gOv020_AiBattleCards[];
extern int func_ov020_02251a84(int player, Ov020AiRule *rule);

int func_ov020_02251628(int player) {
    unsigned int i;
    Ov020AiRule *rule;

    for (i = 0, rule = gOv020_AiBattleCards; i < 4; i++, rule++) {
        if (func_ov020_02251a84(player, rule) != 0) {
            return 1;
        }
    }
    return 0;
}
