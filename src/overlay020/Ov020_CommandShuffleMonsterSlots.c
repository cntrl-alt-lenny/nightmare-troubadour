#include "game/ov020_duel.h"
#include "game/ov020_command.h"
#include "game/ov020_turn_view.h"

extern void func_ov020_021bd034(int oldSource, u16 newSource);
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);
extern int Ov020_IsScreenCommandBusy(int kind);

static inline u16 pack(int side, int slot) {
    return (u8)side | ((u8)slot << 8);
}

void Ov020_CommandShuffleMonsterSlots(void) {
    int side = (gOv020_CommandQueue.current.p & 0x8000) ? 1 : 0;
    int seed = gOv020_CommandQueue.current.a | (gOv020_CommandQueue.current.b << 16);
    int mask = gOv020_CommandQueue.current.c;
    int count;
    int i;
    Ov020Slot saved[5];
    int original[5];
    int shuffled[5];

    switch (gOv020_CommandQueue.step) {
    case 0:
        count = 0;
        for (i = 0; i < 5; i++) {
            if ((mask >> i) & 1) {
                shuffled[count] = i;
                original[count] = shuffled[count];
                count++;
            }
        }
        if (count <= 1) {
            gOv020_CommandQueue.active = 0;
            return;
        }
        data_ov020_0228204c.randomSeed = seed;
        for (i = count - 1; i > 0; i--) {
            int j = Ov020_Random(i + 1);
            int swap = shuffled[i];
            shuffled[i] = shuffled[j];
            shuffled[j] = swap;
        }
        for (i = 0; i < count; i++) {
            func_ov020_021bd034(pack(side, original[i]), pack(side + 2, original[i]));
        }
        for (i = 0; i < count; i++) {
            int slot = original[i];
            Ov020_CopyDuelBytes(&saved[slot], Ov020_GetSlot(side, slot), sizeof(Ov020Slot));
        }
        for (i = 0; i < count; i++) {
            Ov020_CopyDuelBytes(Ov020_GetSlot(side, shuffled[i]), &saved[original[i]], sizeof(Ov020Slot));
        }
        for (i = 0; i < count; i++) {
            func_ov020_021bd034(pack(side + 2, original[i]), pack(side, shuffled[i]));
        }
        Ov020_StartScreenCommand(0x27, side, mask, 0);
        gOv020_CommandQueue.step++;
        return;
    case 1:
        if (Ov020_IsScreenCommandBusy(0x27) == 0) {
            gOv020_CommandQueue.active = 0;
        }
        return;
    }
}
