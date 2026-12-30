#include "../game/ov000_object.h"
#include "../game/ov011_shared.h"
#include "../game/ov000_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} UnkPoint;

extern Ov000Object data_ov011_02292cc4[4];
extern const UnkPoint data_ov011_02282e54[4];
extern const u8 data_ov011_02282e24[4];
extern const u8 data_ov011_02282e28[4];
extern int func_ov011_022762e4(Ov000Object *model, int arg1, int index, int arg3);
extern void func_ov000_021b95a8(Ov000Object *model, int x, int y);

typedef struct {
    UnkPoint unk0[4];
} UnkPoints;

typedef struct {
    u8 unk0[4];
} UnkBytes;

void func_ov011_0227fa24(void) {
    int x = data_ov011_02294508.unk32c_0;
    int y = data_ov011_02294508.unk32c_9;
    UnkPoints points = *(const UnkPoints *)data_ov011_02282e54;
    UnkBytes unk14 = *(const UnkBytes *)data_ov011_02282e24;
    Ov011_0227b6c8 *work = &data_ov011_02292508;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        Ov000Object *model = &data_ov011_02292cc4[i];

        if (work->unk2330_23 != 0 && work->unk2330_18 == i + 1) {
            UnkBytes unk18 = *(const UnkBytes *)data_ov011_02282e28;

            func_ov011_022762e4(model, 0, unk18.unk0[i], work->unk2330_23 - 1);
        } else {
            func_ov011_022762e4(model, 0, 3, unk14.unk0[i] - 1);
        }
        func_ov000_021b95a8(model, (x + points.unk0[i].unk0) << 12, (y + points.unk0[i].unk1) << 12);
        func_ov000_021b9608(model, 1);
        func_ov000_021b952c(model, 4);
    }
}
