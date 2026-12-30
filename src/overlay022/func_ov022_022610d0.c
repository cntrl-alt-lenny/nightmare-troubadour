#include "game/main_shared.h"
#include "game/ov022_shared.h"

extern Ov022_02267e44 data_ov022_02267e44;
extern Main_02096fa8 data_02096fa8;
extern char data_02097575[];
extern u8 data_ov022_02267b90[];

extern int func_ov022_0226145c(void);
extern int func_ov022_02261378(void);
extern BOOL Wireless_IsConnected(void);
extern void func_ov022_02261210(void);
extern void func_ov022_0226170c(int arg0, int arg1);

void func_ov022_022610d0(void) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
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
    row->unk4 = data_02096fa8.unk5cc_3;
    strcpy(row->unk6, data_02097575);
    row->unk17 = data_ov022_02267b90[0];
    for (i = 1; i < 4; i++) {
        scene->unk9c[i].unk0 = 0;
    }
    switch (scene->unk48) {
    case 2:
        if (scene->unk58 != 0) {
            scene->unk48++;
        } else if (scene->unk70 == 0x200) {
            button = func_ov022_0226145c();
            isReturnPressed = func_ov022_02261378();
        }
        break;
    case 3:
        if (Wireless_IsConnected() == 0) {
            scene->unk58 = 0;
            scene->unk48--;
        } else if (scene->unk70 == 0x200 && scene->unk78 == 5) {
            func_ov022_02261210();
        }
        break;
    }
    func_ov022_0226170c(button, isReturnPressed);
}
