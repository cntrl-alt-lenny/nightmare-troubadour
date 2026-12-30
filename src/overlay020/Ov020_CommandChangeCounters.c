#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"
#include "game/ov020_player.h"

extern int Card_GetSpellCounterLimit(int id);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void Ov020_CommandChangeCounters(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int change = gOv020_CommandQueue.current.b;
    int kind = gOv020_CommandQueue.current.c;
    int cardId = Ov020_GetSlot(player, slot)->card.id;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (cardId != 0) {
            int previous = Ov020_GetSlot(player, slot)->counter;

            if (kind != 0) {
                int count = previous - change;

                if (count <= 0) {
                    count = 0;
                }
                Ov020_GetSlot(player, slot)->counter = count;
            } else {
                int limit = Card_GetSpellCounterLimit(cardId);

                int total = previous + change < limit ? previous + change : limit;

                Ov020_GetSlot(player, slot)->counter = total;
                if (player == gOv020_DuelInfo.localPlayer) {
                    Ov020_AddToDuelRecord(0x14, change < limit - previous ? change : limit - previous);
                }
            }
        }
        Ov020_StartScreenCommand(0x25, player, slot,
                (u16)((u8)change | ((u8)kind << 8)) | (Ov020_GetSlot(player, slot)->counter << 16));
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x25) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
