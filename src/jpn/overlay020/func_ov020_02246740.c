#include "../game/ov020_core.h"

typedef unsigned short u16;

extern int func_ov020_022451d4(int player, int cardId, int faceUp, int arg3);
extern void func_ov020_022467d0(int player, int id, int tributeCount, u16 *tributes, Ov020CardStats *stats);
extern int func_ov020_02245b64(int player, int attack, int defense);

int func_ov020_02246740(int player, int cardId, int faceUp, int tributeCount, u16 *tributes,
        int arg5) {
    Ov020CardStats stats;
    int position;

    position = func_ov020_022451d4(player, cardId, faceUp, arg5);
    if (position != -1) {
        return position;
    }
    func_ov020_022467d0(player, cardId, tributeCount, tributes, &stats);
    position = func_ov020_02245b64(player, stats.attack, stats.defense);
    if (position != -1) {
        return position;
    }
    return stats.attack <= stats.defense;
}
