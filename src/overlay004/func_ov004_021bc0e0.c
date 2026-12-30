#include "game/main_shared.h"
#include "game/ov004_shared.h"
#include "game/script_player.h"

extern Main_02094c60 data_02094c60;
extern Ov004_021be730 data_ov004_021be730[][5];

extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern void Touch_GetPoint(int *x, int *y);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_020202fc(int, int);

int func_ov004_021bc0e0(Ov004_021bb7d0 *self) {
    int pressed = 0;
    int x;
    int y;
    int column;
    int row;
    Ov004_021be730 *entry;
    void *object;
    int flags;

    if (data_02094c60.unk44 & 3) {
        pressed = 1;
    } else if (Touch_IsHeld() || func_02006590()) {
        Touch_GetPoint(&x, &y);
        column = (x - 0x13) / 45;
        row = (y - 8) / 45;
        if (column >= 0 && column < 5 && row >= 0 && row < 4) {
            if ((column >= 1 && column <= 3 && row >= 0 && row < 4)
                || (column == 4 && (row == 2 || row == 3))) {
                entry = &data_ov004_021be730[row][column];
                if (entry->unk10 == 10) {
                    self->unk14 = column;
                    self->unk18 = row;
                    if (func_02006590()) {
                        pressed = 1;
                    }
                }
            }
        }
    }
    if (pressed) {
        self->unk2C = 1;
        Sound_PlayEffect(0x42, -1, 0, 1);
        func_020202fc(0, Script_GetSharedValue(0) | 0x2000);
        entry = &data_ov004_021be730[self->unk18][self->unk14];
        object = Script_FindObject(self->script, 5, entry->unk4 + 2);
        flags = ScriptObject_GetValueThunk(object, 0) | 8;
        ScriptObject_SetValue(object, 0, flags);
    }
    return 1;
}
