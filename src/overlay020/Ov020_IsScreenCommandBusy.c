#include "game/ov020_board.h"

typedef struct {
    char pad0[0x578];
} Ov020BoardEntriesView;

typedef struct {
    Ov020BoardEntriesView entries;
    int unk578;
    char pad57C[0x28];
    int unk5A4;
    char pad5A8[0x20];
    int linkCount;
    int linkTimer;
    int unk5D0;
    int unk5D4;
} Ov020BoardView;

typedef struct {
    char pad0[0xbbc];
    int mode;
} Unk_022835d4;

typedef struct {
    u16 active;
    char pad2[0x2a];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
} Ov020ActionMenu;

typedef struct {
    int unk0;
    int unk4;
} Dialog;

typedef struct {
    char pad0[0xc];
    int turnPlayer;
    int phase;
    char pad14[4];
    int playerScale;
    char pad1c[0x30];
    int changeTimer;
    char pad50[0x10];
    int resultBanner;
} Ov020DuelStatus;

typedef struct {
    int mode;
    int unk4;
    int step;
} Ov020Banner;

extern Ov020BoardView data_ov020_02282ec4;
extern Unk_022835d4 data_ov020_022835d4;
extern Ov020ActionMenu data_ov020_022834ac;
extern Dialog data_ov020_02282c80;
extern Ov020DuelStatus data_ov020_02283560;
extern Ov020Banner data_ov020_02282eb4;

extern int func_ov020_0225ec08(Dialog *dialog);
extern int func_ov020_0226e01c(Ov020DuelStatus *status);
extern int func_ov020_02265690(Ov020Banner *banner);
extern int func_ov020_02268fa8(Ov020BoardView *board);

int Ov020_IsScreenCommandBusy(int screen) {
    switch (screen) {
    case 0:
    case 18:
    case 21:
    case 25:
    case 26:
        return Ov020_AreBoardCardsAnimating((Ov020BoardEntries *)&data_ov020_02282ec4.entries);
    case 16:
        if (Ov020_AreBoardCardsAnimating((Ov020BoardEntries *)&data_ov020_02282ec4.entries) || data_ov020_022835d4.mode == 0x15) {
            return 1;
        }
        return 0;
    case 3:
        return data_ov020_022834ac.active;
    case 49:
    case 50:
        return func_ov020_0225ec08(&data_ov020_02282c80);
    case 13:
    case 14:
        return func_ov020_0226e01c(&data_ov020_02283560);
    case 4:
    case 5:
        if (func_ov020_02265690(&data_ov020_02282eb4) || func_ov020_0226e01c(&data_ov020_02283560)) {
            return 1;
        }
        return 0;
    case 1:
        if (func_ov020_02265690(&data_ov020_02282eb4) || data_ov020_022835d4.mode == 0x1a) {
            return 1;
        }
        return 0;
    case 2:
        if (func_ov020_0226e01c(&data_ov020_02283560) || data_ov020_022835d4.mode == 0x1b) {
            return 1;
        }
        return 0;
    case 33:
        if (func_ov020_02265690(&data_ov020_02282eb4) || data_ov020_022835d4.mode == 5) {
            return 1;
        }
        return 0;
    case 30:
        return data_ov020_022835d4.mode == 0xa;
    case 31:
        return data_ov020_022835d4.mode == 3;
    case 29:
        return data_ov020_022835d4.mode == 4;
    case 35:
        return data_ov020_022835d4.mode == 6;
    case 34:
        return data_ov020_022835d4.mode == 8;
    case 32:
        return data_ov020_022835d4.mode == 9;
    case 27:
        if (Ov020_AreBoardCardsAnimating((Ov020BoardEntries *)&data_ov020_02282ec4.entries) || data_ov020_022835d4.mode == 0xb) {
            return 1;
        }
        return 0;
    case 24:
        if (Ov020_AreBoardCardsAnimating((Ov020BoardEntries *)&data_ov020_02282ec4.entries) || data_ov020_022835d4.mode == 0xc) {
            return 1;
        }
        return 0;
    case 36:
        return data_ov020_022835d4.mode == 0xe;
    case 37:
        return data_ov020_022835d4.mode == 0xd;
    case 19:
        return data_ov020_022835d4.mode == 0x14;
    case 39:
        return data_ov020_022835d4.mode == 0x16;
    case 12:
        if (func_ov020_02265690(&data_ov020_02282eb4) || data_ov020_022835d4.mode == 2) {
            return 1;
        }
        return 0;
    case 51:
    case 52:
        if (func_ov020_02265690(&data_ov020_02282eb4) || data_ov020_022835d4.mode == 1) {
            return 1;
        }
        return 0;
    case 53:
        return data_ov020_022835d4.mode == 0x10;
    case 55:
        return data_ov020_022835d4.mode == 0x18;
    case 56:
        return data_ov020_022835d4.mode == 0x17;
    case 57:
        return data_ov020_022835d4.mode == 0x19;
    case 58:
        return data_ov020_022835d4.mode == 0x11;
    case 59:
        return data_ov020_022835d4.mode == 0x12;
    case 60:
        return data_ov020_022835d4.mode == 0x13;
    case 6:
        return data_ov020_022835d4.mode == 0xf;
    case 47:
        if (func_ov020_02265690(&data_ov020_02282eb4) || func_ov020_02268fa8(&data_ov020_02282ec4)) {
            return 1;
        }
        return 0;
    case 42:
    case 45:
        return data_ov020_022835d4.mode == 7;
    default:
        return func_ov020_02268fa8(&data_ov020_02282ec4);
    }
}
