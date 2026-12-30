#include <runtime/string.h>
#include "../game/ov022_shared.h"
#include "../game/save.h"

extern char data_02095c55[];
extern u8 data_ov022_0227c8c8[];
extern int func_ov022_02276224(void);
extern int func_ov022_02276140(void);
extern BOOL Wireless_IsConnected(void);
extern void func_ov022_02275fd8(void);
extern void func_ov022_022764d4(int arg0, int arg1);

void func_ov022_02275e98(void) {
    Ov022_02267e44 *scene = &data_ov022_0227cb84;
    int button = 2;
    int isReturnPressed = 0;
    Ov022_02267e44Part9C *row;
    int i;

    scene->unk94 = -1;
    if (scene->unk70 <= 0x100) {
        return;
    }
    scene->unk98 = 0;
    row = &scene->unk9c[0];
    row->unk0 = 5;
    row->languages.unk0 = gSave.unk5cc_3;
    strcpy(row->names.unk0, data_02095c55);
    row->names.unk11[0] = data_ov022_0227c8c8[0];
    for (i = 1; i < 4; i++) {
        scene->unk9c[i].unk0 = 0;
    }
    switch (scene->unk48) {
    case 2:
        if (scene->unk58 != 0) {
            scene->unk48++;
        } else if (scene->unk70 == 0x200) {
            button = func_ov022_02276224();
            isReturnPressed = func_ov022_02276140();
        }
        break;
    case 3:
        if (Wireless_IsConnected() == 0) {
            scene->unk58 = 0;
            scene->unk48--;
        } else if (scene->unk70 == 0x200 && scene->unk78 == 5) {
            func_ov022_02275fd8();
        }
        break;
    }
    func_ov022_022764d4(button, isReturnPressed);
}
