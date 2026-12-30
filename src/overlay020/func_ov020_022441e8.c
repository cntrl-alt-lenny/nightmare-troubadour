#include "game/ov020_chain_state.h"
#include "game/ov020_player.h"
#include "game/ov020_shared.h"
#include "game/ov020_turn_view.h"

typedef struct {
    u32 copy : 8;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 unk15 : 1;
    u32 unk16 : 16;
} SummonMessage;

typedef struct {
    u8 pad0[0x80];
    u16 unk80;
} Unk_02280674;

typedef struct {
    u8 pad0[0x6c];
    u16 unk6c;
} Unk_02282a4c;

extern Unk_02280674 data_ov020_02280674;
extern Unk_02282a4c data_ov020_02282a4c;
extern u16 data_ov020_0227c788[];
extern int Ov020_CanPlayHandOrSetCard(Ov020Effect *effect, Ov020Effect *other);
extern void Ov020_RequestCardPrompt(int player, int id);
extern void func_ov020_021d5e10(int player, int slot);
extern int func_ov020_021e04ec(u32 packed, int copy, int value);
extern int func_ov020_021ddc38(void);

int func_ov020_022441e8(int event) {
    SummonMessage message;

    message.player = data_ov020_0227f840.player;
    message.slot = data_ov020_0227f840.slot;
    message.copy = Ov020_GetSlot(message.player, message.slot)->card.player +
            Ov020_GetSlot(message.player, message.slot)->card.index * 2;
    message.faceUp = Ov020_GetSlot(message.player, message.slot)->faceUp;
    message.position = Ov020_GetSlot(message.player, message.slot)->battlePosition;
    message.unk15 = 0;

    switch (data_ov020_0227f840.phase) {
    case 3:
        if (data_ov020_02280674.unk80 > 1) {
            data_ov020_0227f840.phase = 8;
            return 0;
        }
        if (Ov020_GetSlot(message.player, message.slot)->card.id == 0) {
            return 1;
        }
        data_ov020_02282a4c.unk6c = 0;
        gOv020_Chain.eventCount = 0;
        data_ov020_0227f840.unk15 = data_ov020_0228204c.turnPlayer;
        data_ov020_0227f840.unk16 = 0;
        data_ov020_0227f840.phase++;
    case 4:
        for (; data_ov020_0227f840.unk16 < 2u; data_ov020_0227f840.unk16++) {
            int id = data_ov020_0227c788[data_ov020_0227f840.unk16];
            int player = data_ov020_0227f840.unk15;
            int slot;

            for (slot = 5; slot < 10; slot++) {
                if (id == Ov020_GetSlot(player, slot)->card.id) {
                    Ov020Effect effect = {0};

                    effect.id = (u16)id;
                    effect.player = (u16)player;
                    effect.slot = (u16)slot;
                    effect.event = (u16)event;
                    effect.copy = (u16)(Ov020_GetSlot(player, effect.slot)->card.player +
                            Ov020_GetSlot(player, effect.slot)->card.index * 2);
                    effect.value = *(u32 *)&message;
                    if (Ov020_CanPlayHandOrSetCard(&effect, 0)) {
                        Ov020_RequestCardPrompt(player, id);
                        data_ov020_0227f840.unk17 = slot;
                        data_ov020_0227f840.phase++;
                        return 0;
                    }
                }
            }
        }
        data_ov020_0227f840.unk15 = 1 - data_ov020_0227f840.unk15;
        data_ov020_0227f840.unk16 = 0;
        if (data_ov020_0227f840.unk15 == data_ov020_0228204c.turnPlayer) {
            data_ov020_0227f840.phase = 8;
        }
        return 0;
    case 5:
        if (data_ov020_02282a4c.unk6c != 0) {
            data_ov020_0227f840.phase++;
            return 0;
        }
        data_ov020_0227f840.unk16++;
        data_ov020_0227f840.phase--;
        return 0;
    case 6: {
        int player = data_ov020_0227f840.unk15;
        int slot = data_ov020_0227f840.unk17;

        func_ov020_021d5e10(player, slot);
        func_ov020_021e04ec((((u32)player << 31) & 0x80000000) | (((u32)event << 25) & 0x7e000000) |
                        (((u32)slot << 16) & 0x1f0000) |
                        (Ov020_GetSlot(player, slot)->card.id & 0xffff),
                (u16)(Ov020_GetSlot(player, slot)->card.player +
                        Ov020_GetSlot(player, slot)->card.index * 2),
                *(u32 *)&message);
        data_ov020_0227f840.phase++;
        return 0;
    }
    case 7:
        if (func_ov020_021ddc38() == 0) {
            data_ov020_0227f840.phase = 8;
        }
        return 0;
    }
    return 1;
}
