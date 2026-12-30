#include "game/ov020_effect.h"
#include "game/ov020_shared.h"

extern Ov020_02280274 data_ov020_02280274;
extern int Ov020_GetRawCardIdAt(int player, int slot, int index);
extern int Card_IsToken(int id);
extern u32 Card_GetType(int id);

int func_ov020_021e9528(int player, int slot, int index) {
    int id;

    if (player != data_ov020_02280274.unk484->player) {
        return 0;
    }
    if (slot <= 4 || slot == 11) {
        id = Ov020_GetRawCardIdAt(player, slot, index);
        if (Card_IsToken(id) != 0) {
            return 0;
        }
        switch (Card_GetType(id)) {
        case 11:
        case 12:
        case 16:
            return 0x800;
        }
    }
    return 0;
}
