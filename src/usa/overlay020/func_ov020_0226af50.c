#include "../game/sprite_cell.h"
#include "nnsys/g2d.h"
#include "../game/ov020_status.h"
#include "../game/ov020_battle.h"
#include "../game/ov020_duel_info.h"

typedef struct OamManager OamManager;
extern Ov020BattleWord data_ov020_0227d578[];
extern Ov020BattleWord data_ov020_0227d57c[];
extern Ov020BattleWord data_ov020_0227d580[];
extern OamManager data_ov020_02280734;

extern int Card_GetDefence(int id);
extern int Card_GetAttack(int id);

void func_ov020_0226af50(Ov020DuelStatus *status, int side) {
    Sprite sprite;
    int x, player, defending, i, value, baseValue, tile;

    if (status->unk58 == 0) {
        return;
    }
    if (gOv020_Battle.direct != 0 && side != gOv020_Battle.player) {
        return;
    }
    sprite.attr01 = 0x2000;
    sprite.attr2 = 0;
    x = side == gOv020_DuelInfo.localPlayer ? 0x20 : 0x98;
    player = side == gOv020_Battle.player ? gOv020_Battle.player : 1 - gOv020_Battle.player;
    defending = (side != gOv020_Battle.player && data_ov020_0227d570[player].value != 0) ? 1 : 0;
    for (i = 0; i < 3; i++) {
        sprite.attr01 = ((x & 0x1ff) << 16) | ((sprite.attr01 & 0xfe00ff00) | 0xb0);
        sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((0x3d80 + ((defending * 3 + 10 + i) << 6)) / 32);
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
        x += 8;
    }
    x += 0x28;
    if (defending) {
        value = data_ov020_0227d580[player].value;
        baseValue = Card_GetDefence(data_ov020_0227d578[player].value);
    } else {
        value = data_ov020_0227d57c[player].value;
        baseValue = Card_GetAttack(data_ov020_0227d578[player].value);
    }
    if (value > baseValue) {
        tile = 0x4180;
    } else if (value < baseValue) {
        tile = 0x4400;
    } else {
        tile = 0x3d80;
    }
    do {
        sprite.attr01 = ((x & 0x1ff) << 16) | ((sprite.attr01 & 0xfe00ff00) | 0xb0);
        sprite.attr2 = (sprite.attr2 & ~0x3ff) | ((tile + ((value % 10) << 6)) / 32);
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
        value /= 10;
        x -= 8;
    } while (value != 0);
}
