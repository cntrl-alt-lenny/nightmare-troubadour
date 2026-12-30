#include "game/ov020_duel.h"
#include "game/ov020_list.h"

extern void Ov020_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int func_ov020_021b8d84(const char *line);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

/* Variadic: the original spills r0-r3 on entry. */
void func_ov020_021b8a44(char *script, ...) {
    char line[256];
    int player;
    int slot;
    Ov020Node *node;
    u32 i;

    gOv020_Duel.players[0].lifePoints = 8000;
    gOv020_Duel.players[1].lifePoints = 8000;
    gOv020_Duel.players[0].nextIndex = 1;
    gOv020_Duel.players[1].nextIndex = 1;
    Ov020_QueueCommand(1, 0, 0, 0);
    while (Ov020_ReadPuzzleLine(line, sizeof(line), &script)) {
        if (func_ov020_021b8d84(line)) {
            break;
        }
    }
    gOv020_Duel.players[0].lastIndex = gOv020_Duel.players[0].nextIndex - 1;
    gOv020_Duel.players[1].lastIndex = gOv020_Duel.players[1].nextIndex - 1;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 10; slot++) {
            int id = Ov020_GetSlot(player, slot)->card.id;
            if (id) {
                Ov020_GetSlot(player, slot)->card.id = 0;
                Ov020_QueueCommand((player ? 0x8000 : 0) | 0x72, slot & 0xff, id,
                        Ov020_GetSlot(player, slot)->faceUp
                                + Ov020_GetSlot(player, slot)->battlePosition * 10);
            }
        }
    }
    for (i = 0; i < gOv020_CardList.count; i++) {
        node = &data_ov020_022821f4[i + 1];
        Ov020_QueueCommand(((node->value & 0xff) ? 0x8000 : 0) | 0x35,
                (u8)(node->value >> 8) | (node->kind << 4), node->pair, 0);
        node->kind = 0;
    }
    gOv020_CardList.count = 0;
    Ov020_QueueCommand(0x53, 0, gOv020_Duel.players[0].handCount, 0);
    Ov020_QueueCommand(0x8053, 0, gOv020_Duel.players[1].handCount, 0);
    gOv020_Duel.players[0].handCount = 0;
    gOv020_Duel.players[1].handCount = 0;
    Ov020_StartScreenCommand(0xd, 0, gOv020_Duel.players[0].lifePoints, 0);
    Ov020_StartScreenCommand(0xd, 1, gOv020_Duel.players[1].lifePoints, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xd, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xd, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xc, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xc, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xe, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xe, 0);
    Ov020_StartScreenCommand(0x14, 0, 0xf, 0);
    Ov020_StartScreenCommand(0x14, 1, 0xf, 0);
}
