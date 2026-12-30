#include "game/ov020_chain_state.h"
#include "game/ov020_event_detail.h"

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 18;
} Ov020CardWord;

extern u32 Ov020_FindCard(u32 copy);
extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern u32 Card_GetLevel(int id);

int Ov020_AiRepliesWithTimeMachine(Ov020Effect *effect) {
    u32 i;

    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        if (gOv020_Chain.events[i] == 22) {
            Ov020EventDetail *detail = &gOv020_Chain_EventDetails[i];
            u32 location = Ov020_FindCard(detail->copy);

            if (location != 0x1000) {
                Ov020CardWord *card = Ov020_GetCardWord((u8)location, (u8)((u16)location >> 8),
                        (u16)(location >> 16));

                u32 player = detail->departure.controller;

                if (player == effect->player) {
                    if ((int)Card_GetLevel(card->id) > 4) {
                        return 1;
                    }
                }
                switch (card->id) {
                case 0xfd6:
                case 0x11e4:
                    if (card->player == effect->player) {
                        return 1;
                    }
                    break;
                }
            }
        }
    }
    return 0;
}
