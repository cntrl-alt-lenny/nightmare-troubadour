#include "game/ov001_shared.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} UnkPos;

typedef struct {
    UnkPos unk0[4];
} UnkPosTable;

typedef struct {
    int unk0[5];
} UnkOrder;

extern const UnkPosTable data_ov001_02262d6c;
extern const UnkOrder data_ov001_02262dfc;
extern u8 data_ov001_0226d5b0[];
extern Ov001_022631e8 data_ov001_022631e8;
extern void func_ov001_02260390(int unused0, int unused1, int value, int x, int y, int width, int digits, int pad);
extern void func_ov001_02260314(int unused, int row, int x, int y, int width);

int func_ov001_02260174(void) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    Ov001_022631e8PartA3C8 *lists = (Ov001_022631e8PartA3C8 *)data_ov001_0226d5b0;
    UnkPosTable pos = data_ov001_02262d6c;
    int counts[4];
    int total;
    unsigned int i;

    counts[0] = lists->unk0[0].unk44c + lists->unk0[1].unk44c + lists->unk0[2].unk44c;
    counts[1] = lists->unk0[4].unk44c;
    counts[2] = lists->unk0[5].unk44c;
    total = counts[0] + counts[1] + counts[2];
    counts[3] = total;
    for (i = 0; i < 4; i++) {
        func_ov001_02260390((int)&work->unka3c8.unk0[i], 0, counts[i], pos.unk0[i].unk0, pos.unk0[i].unk1, 5, 2, 0);
    }
    if (total != 0) {
        UnkOrder order = data_ov001_02262dfc;
        int row;
        int sum = 0;

        for (row = 0; row < 5; row++) {
            int count = lists->unk0[order.unk0[row]].unk44c;
            int left = sum * 0x98 / total + 10;
            int right = (sum + count) * 0x98 / total + 10;

            func_ov001_02260314((int)&work->unka3c8.unk0[row].unk1b8, row, left, 6, right - left);
            sum += count;
        }
    }
    return 1;
}
