#include "game/ov020_duel.h"

extern int Ov020_SlotHasEffect(int player, int slot, int effectId);
extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern u32 Ov020_FindCard(u32 copy);
extern void Ov020_QueueShowCardEffect(int player, int cardId);

int func_ov020_02237850(int player) {
    if (Ov020_SlotHasEffect(player, 0xb, 0x12c8) != 0) {
        int current = Ov020_GetSlot(player, 0xb)->chain;

        while (current != 0) {
            Ov020Node *node = &data_ov020_022821f4[current];

            current = node->next;
            if (node->kind == 1 && node->pair == 0x12c8) {
                int remaining = 4 - ((u32)node->parameter >> 1);

                Ov020_QueueCommand((u16)((player ? 0x8000 : 0) | 0x3a), 0x12c8, 1,
                        (u16)remaining);
                if (node->parameter == 0) {
                    int copy = node->value;
                    u32 found = Ov020_FindCard(copy);

                    if ((((u16)found >> 8) & 0xff) == 0xf) {
                        int owner = (u8)found;

                        Ov020_QueueShowCardEffect(player, 0x12c8);
                        Ov020_QueueCommand(0x3e,
                                (u16)(((owner & 1) | 0x1e) | ((copy & 0xff) << 6)),
                                (u16)(((gOv020_Duel.players[player & 1].handCount & 0xff) << 6)
                                        | ((player & 1) | 0x16)),
                                0);
                    }
                }
            }
        }
    }
    return 1;
}
