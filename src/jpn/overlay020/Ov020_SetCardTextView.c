#include "../game/ov020_view.h"
#include "../game/ov020_status.h"
#include "../game/ov020_shared.h"

extern u32 data_02092534;
extern u32 data_02067004;

extern void func_ov020_0226c1cc(Ov020DuelStatus *status, int visible);
extern void func_ov020_0226c6a0(Ov020CardText *text, int visible);

void Ov020_SetCardTextView(int showText) {
    data_ov020_02280448.unkA4 = showText;
    if (showText != 0) {
        func_ov020_0226c1cc(&data_ov020_02280edc, 0);
        func_ov020_0226c6a0(&data_ov020_02280f40, 1);
        data_02092534 = 1;
        data_02067004 = 0;
    } else {
        func_ov020_0226c6a0(&data_ov020_02280f40, 0);
        func_ov020_0226c1cc(&data_ov020_02280edc, 1);
        data_02092534 = 0;
        data_02067004 = 1;
    }
}
