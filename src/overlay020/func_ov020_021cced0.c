#include "game/ov020_command.h"
#include "game/ov020_duel_info.h"

typedef struct {
    u32 unk0 : 13;
    u32 unk0_13 : 19;
    u32 pad4[2];
    int unkC;
    u16 unk10;
    u16 pad12;
    u32 unk14;
} Unk_021ca8b8;

extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);
extern int func_0202a6c8(int id);
extern void Ov020_AddToDuelRecord(int id, int amount);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

void func_ov020_021cced0(void) {
    int player = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int slot = gOv020_CommandQueue.current.a;
    int change = gOv020_CommandQueue.current.b;
    int kind = gOv020_CommandQueue.current.c;
    int cardId = func_ov020_021ca8b8(player, slot)->unk0;

    switch (gOv020_CommandQueue.step) {
    case 0:
        if (cardId != 0) {
            int previous = func_ov020_021ca8b8(player, slot)->unk10;

            if (kind != 0) {
                int count = previous - change;

                if (count <= 0) {
                    count = 0;
                }
                func_ov020_021ca8b8(player, slot)->unk10 = count;
            } else {
                int limit = func_0202a6c8(cardId);

                int total = previous + change < limit ? previous + change : limit;

                func_ov020_021ca8b8(player, slot)->unk10 = total;
                if (player == gOv020_DuelInfo.localPlayer) {
                    Ov020_AddToDuelRecord(0x14, change < limit - previous ? change : limit - previous);
                }
            }
        }
        Ov020_StartScreenCommand(0x25, player, slot,
                (u16)((u8)change | ((u8)kind << 8)) | (func_ov020_021ca8b8(player, slot)->unk10 << 16));
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x25) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
