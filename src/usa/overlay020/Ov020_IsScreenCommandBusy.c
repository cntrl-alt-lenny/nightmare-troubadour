#include "../game/ov020_view.h"
#include "../game/ov020_dialog.h"
#include "../game/ov020_banner.h"
#include "../game/ov020_status.h"
#include "../game/ov020_board.h"
#include "../game/ov020_shared.h"

extern int func_ov020_0225c904(Ov020Dialog *dialog);
extern int func_ov020_0226bcac(Ov020DuelStatus *status);
extern int func_ov020_02263324(Ov020Banner *banner);
extern int func_ov020_02266c3c(Ov020BoardView *board);

int Ov020_IsScreenCommandBusy(int screen) {
    switch (screen) {
    case 0:
    case 18:
    case 21:
    case 25:
    case 26:
        return Ov020_AreBoardCardsAnimating(&data_ov020_02280ae0.entries);
    case 16:
        if (Ov020_AreBoardCardsAnimating(&data_ov020_02280ae0.entries) || data_ov020_022811f0.mode == 0x15) {
            return 1;
        }
        return 0;
    case 3:
        return data_ov020_022810c8.active;
    case 49:
    case 50:
        return func_ov020_0225c904(&data_ov020_022808a0);
    case 13:
    case 14:
        return func_ov020_0226bcac(&data_ov020_0228117c);
    case 4:
    case 5:
        if (func_ov020_02263324(&data_ov020_02280ad0) || func_ov020_0226bcac(&data_ov020_0228117c)) {
            return 1;
        }
        return 0;
    case 1:
        if (func_ov020_02263324(&data_ov020_02280ad0) || data_ov020_022811f0.mode == 0x1a) {
            return 1;
        }
        return 0;
    case 2:
        if (func_ov020_0226bcac(&data_ov020_0228117c) || data_ov020_022811f0.mode == 0x1b) {
            return 1;
        }
        return 0;
    case 33:
        if (func_ov020_02263324(&data_ov020_02280ad0) || data_ov020_022811f0.mode == 5) {
            return 1;
        }
        return 0;
    case 30:
        return data_ov020_022811f0.mode == 0xa;
    case 31:
        return data_ov020_022811f0.mode == 3;
    case 29:
        return data_ov020_022811f0.mode == 4;
    case 35:
        return data_ov020_022811f0.mode == 6;
    case 34:
        return data_ov020_022811f0.mode == 8;
    case 32:
        return data_ov020_022811f0.mode == 9;
    case 27:
        if (Ov020_AreBoardCardsAnimating(&data_ov020_02280ae0.entries) || data_ov020_022811f0.mode == 0xb) {
            return 1;
        }
        return 0;
    case 24:
        if (Ov020_AreBoardCardsAnimating(&data_ov020_02280ae0.entries) || data_ov020_022811f0.mode == 0xc) {
            return 1;
        }
        return 0;
    case 36:
        return data_ov020_022811f0.mode == 0xe;
    case 37:
        return data_ov020_022811f0.mode == 0xd;
    case 19:
        return data_ov020_022811f0.mode == 0x14;
    case 39:
        return data_ov020_022811f0.mode == 0x16;
    case 12:
        if (func_ov020_02263324(&data_ov020_02280ad0) || data_ov020_022811f0.mode == 2) {
            return 1;
        }
        return 0;
    case 51:
    case 52:
        if (func_ov020_02263324(&data_ov020_02280ad0) || data_ov020_022811f0.mode == 1) {
            return 1;
        }
        return 0;
    case 53:
        return data_ov020_022811f0.mode == 0x10;
    case 55:
        return data_ov020_022811f0.mode == 0x18;
    case 56:
        return data_ov020_022811f0.mode == 0x17;
    case 57:
        return data_ov020_022811f0.mode == 0x19;
    case 58:
        return data_ov020_022811f0.mode == 0x11;
    case 59:
        return data_ov020_022811f0.mode == 0x12;
    case 60:
        return data_ov020_022811f0.mode == 0x13;
    case 6:
        return data_ov020_022811f0.mode == 0xf;
    case 47:
        if (func_ov020_02263324(&data_ov020_02280ad0) || func_ov020_02266c3c(&data_ov020_02280ae0)) {
            return 1;
        }
        return 0;
    case 42:
    case 45:
        return data_ov020_022811f0.mode == 7;
    default:
        return func_ov020_02266c3c(&data_ov020_02280ae0);
    }
}
