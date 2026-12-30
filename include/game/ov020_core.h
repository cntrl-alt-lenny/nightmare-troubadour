/* game/ov020_core.h: overlay 20, the duel. */
#ifndef GAME_OV020_CORE_H_
#define GAME_OV020_CORE_H_

/* Working stats of one card on the field. A set bit in a mask switches off effects from the card's
 * own side (1) or the other side (2). */
typedef struct Ov020CardStats {
    union {
        struct {
            int id;
            int unk04[3];
            int attack;         /* 0x10 */
            int defense;        /* 0x14 */
        };
        int values[6];
    };
} Ov020CardStats;

void Ov020_ComputeCardStats(int player, int slot, Ov020CardStats *stats);

#endif /* GAME_OV020_CORE_H_ */
