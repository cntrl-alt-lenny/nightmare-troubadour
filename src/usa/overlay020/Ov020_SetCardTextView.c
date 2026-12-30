#include "../game/ov020_view.h"
#include "../game/ov020_status.h"
#include "../game/ov020_shared.h"

extern u32 data_02092594;
extern u32 data_02067044;

extern void func_ov020_0226c460(Ov020DuelStatus *status, int visible);
extern void func_ov020_0226c934(Ov020CardText *text, int visible);

void Ov020_SetCardTextView(int showText) {
    data_ov020_022806e8.unkA4 = showText;
    if (showText != 0) {
        func_ov020_0226c460(&data_ov020_0228117c, 0);
        func_ov020_0226c934(&data_ov020_022811e0, 1);
        data_02092594 = 1;
        data_02067044 = 0;
    } else {
        func_ov020_0226c934(&data_ov020_022811e0, 0);
        func_ov020_0226c460(&data_ov020_0228117c, 1);
        data_02092594 = 0;
        data_02067044 = 1;
    }
}
