#include "../game/ov011_shared.h"

typedef struct {
    u8 columns;
    u8 rows;
} GridSize;

typedef struct {
    GridSize unk0[4];
} UnkStruct_0226c00c;

extern const UnkStruct_0226c00c data_ov011_02282e4c;
extern void func_ov011_02281178(int row, int column, int *x, int *y, int *width, int *height);
extern u32 func_ov000_021bb960(void);

int func_ov011_0227e0dc(void) {
    Ov011_0227b6c8 *ptr = &data_ov011_02292508;
    u32 row = data_ov011_02293508.unkd74_1;
    u32 column = data_ov011_02293508.unkd74_5;

    if (row == 2) {
        UnkStruct_0226c00c sizes = data_ov011_02282e4c;
        int touchX;
        int touchY;
        int x;
        int y;
        int width;
        int height;

        func_ov011_02281178(row, column, &x, &y, &width, &height);
        width += 7;
        height += 7;
        Touch_GetPoint(&touchX, &touchY);
        switch (column) {
        case 1:
        case 2: {
            int pointX;
            int cellWidth;
            int gridY;
            int gridX;

            if (func_ov000_021bb960() != 0 && touchX >= x + width && touchX < x + width * 2 && touchY >= y &&
                touchY < y + width) {
                ptr->unk1d74_9 = 1;
                return 1;
            }
            pointX = touchX;
            cellWidth = width;
            gridY = (touchY - y) / height;
            gridX = (pointX - x) / cellWidth;
            if (gridX == 0 && gridY == 0) {
                ptr->unk1d74_9 = 0;
                return 1;
            }
            if (column == 2) {
                x -= cellWidth;
            }
            y += height;
            if (pointX >= x && pointX < x + cellWidth * sizes.unk0[column - 1].columns && touchY >= y &&
                touchY < y + height * sizes.unk0[column - 1].rows) {
                ptr->unk1d74_9 =
                    (pointX - x) / cellWidth + (touchY - y) / height * sizes.unk0[column - 1].columns + 2;
                return 1;
            }
            break;
        }
        default:
            if (touchX >= x && touchX < x + width * sizes.unk0[column - 1].columns && touchY >= y &&
                touchY < y + height * (sizes.unk0[column - 1].rows + 1)) {
                ptr->unk1d74_9 = (touchX - x) / width + (touchY - y) / height * sizes.unk0[column - 1].columns;
                return 1;
            }
            break;
        }
    }
    return 0;
}
