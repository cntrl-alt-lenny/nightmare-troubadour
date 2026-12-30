#include "game/main_shared.h"
#include "game/ov000_object.h"
#include "game/ov011_shared.h"

typedef struct {
    u8 row;
    u8 column;
} CursorPos;

typedef struct {
    CursorPos up;
    CursorPos down;
    CursorPos right;
    CursorPos left;
} CursorMoves;

typedef struct {
    CursorMoves unk0[5][9];
} CursorTable;

struct SoundEntry;

extern const CursorTable data_ov011_0226c0dc;
extern Main_02094c60 data_02094c60;

extern int func_02006590(void);
extern void func_ov011_0226a278(Ov011_0226a278 *self);
extern void func_ov011_02268360(void);
extern void func_ov011_02267758(void);
extern void func_ov011_0226a060(Ov000Object *objs, int x, int y, int stepX, int stepY);

void func_ov011_02269c04(Ov011_0226a278 *self) {
    CursorTable table = data_ov011_0226c0dc;

    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (!Touch_IsHeld() && !func_02006590()) {
        if (data_02094c60.unk46 & 0x40) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].up.row;
            self->unk370_5 = table.unk0[row][column].up.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].down.row;
            self->unk370_5 = table.unk0[row][column].down.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x10) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].right.row;
            self->unk370_5 = table.unk0[row][column].right.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].left.row;
            self->unk370_5 = table.unk0[row][column].left.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        if (data_02094c60.unk46 & 0xf0) {
            func_ov011_0226a278(self);
            func_ov011_02268360();
            func_ov011_02267758();
        }
    }
    func_ov011_0226a060(self->unk0, self->unk374, self->unk378, self->unk37c, self->unk380);
}
