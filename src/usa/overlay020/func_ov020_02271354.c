#include "../game/ov020_board.h"
#include "game/types.h"
#include "../game/ov020_duel_info.h"

/* One table of x, y, z rows; the original has a symbol for each column. */
extern const short data_ov020_0227d20c[][3];
extern const short data_ov020_0227d20e[][3];
extern const short data_ov020_0227d210[][3];
extern Ov020HandView data_ov020_02280ec0[2];
extern Ov020PileView data_ov020_02280d60[2][4];
extern void Copy32(const void *src, void *dst, unsigned int size);

int func_ov020_02271354(void *unused, int player, int area, int index, Ov020EffectPoint *out) {
    Ov020EffectPoint position;

    if (area < 0 || area >= 16) {
        position.x = data_ov020_0227d20c[11][0];
        position.y = data_ov020_0227d20c[11][1];
        position.z = data_ov020_0227d20c[11][2];
        Copy32(&position, out, sizeof(position));
        return 1;
    }
    position.x = data_ov020_0227d20c[area][0];
    position.y = data_ov020_0227d20e[area][0];
    position.z = data_ov020_0227d210[area][0];
    if (area == 11) {
        Ov020HandView *hand = &data_ov020_02280ec0[player];
        int count = hand->count;

        if (count >= 8) {
            count = 8;
        }
        index -= hand->first;
        if (count > 0) {
            position.x += (2 * index - (count - 1)) * 28;
        }
    } else if ((u32)(area - 12) <= 3) {
        Ov020PileView *pile = &data_ov020_02280d60[player][area - 12];
        int count = pile->count;

        if (count > 40) {
            count = 40;
        }
        position.y += count * 20 / 40;
    }
    if (player == (gOv020_DuelInfo.localPlayer ^ 1)) {
        position.x = -position.x;
        position.z = -position.z;
    }
    Copy32(&position, out, sizeof(position));
    return 1;
}
