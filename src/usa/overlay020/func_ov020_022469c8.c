#include "../game/ov020_core.h"

typedef unsigned short u16;

extern int func_ov020_0224545c(int player, int cardId, int faceUp, int arg3);
extern void func_ov020_02246a58(int player, int id, int tributeCount, u16 *tributes, Ov020CardStats *stats);
extern int func_ov020_02245dec(int player, int attack, int defense);

int func_ov020_022469c8(int player, int cardId, int faceUp, int tributeCount, u16 *tributes,
        int arg5) {
    Ov020CardStats stats;
    int position;

    position = func_ov020_0224545c(player, cardId, faceUp, arg5);
    if (position != -1) {
        return position;
    }
    func_ov020_02246a58(player, cardId, tributeCount, tributes, &stats);
    position = func_ov020_02245dec(player, stats.attack, stats.defense);
    if (position != -1) {
        return position;
    }
    return stats.attack <= stats.defense;
}
