#include "game/ov020_shared.h"
#include "game/ov020_view.h"

typedef struct SoundEntry SoundEntry;

extern int func_ov020_0226ac50(unsigned short *active);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern void Ov020_SetCardTextView(int view);
extern void func_ov020_0226a980(Ov020_022834ac *menu, int active);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0226a8dc(Ov020_022834ac *menu) {
    int isDraw = func_ov020_0226ac50(&menu->active);
    Ov020BoardWord cursor;
    int action;

    cursor.raw = data_ov020_022833c4.unk90.raw;
    action = isDraw ? 12 : 11;
    func_ov020_0222c098(cursor.location.player, cursor.location.area, cursor.location.index, action);
    if (data_ov020_02282ac8.unkA4 != 0) {
        Ov020_SetCardTextView(0);
    }
    func_ov020_0226a980(menu, 0);
    if (isDraw == 0) {
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
}
