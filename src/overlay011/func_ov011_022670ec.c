typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd74];
    u32 unkd74_0 : 1;
    u32 unkd74_1 : 4;
    u32 unkd74_5 : 4;
    int unkd74_9 : 8;
    u32 unkd74_17 : 15;
} UnkStruct_0227c6c8;

typedef struct {
    u8 pad0[0x1d74];
    u32 unk1d74_0 : 1;
    u32 unk1d74_1 : 4;
    u32 unk1d74_5 : 4;
    int unk1d74_9 : 8;
    u32 unk1d74_17 : 15;
} UnkStruct_0227b6c8;

typedef struct {
    u8 columns;
    u8 rows;
} GridSize;

typedef struct {
    GridSize unk0[4];
} UnkStruct_0226c00c;

extern UnkStruct_0227c6c8 data_ov011_0227c6c8;
extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern const UnkStruct_0226c00c data_ov011_0226c00c;
extern void func_ov011_0226a324(int row, int column, int *x, int *y, int *width, int *height);
extern void Touch_GetPoint(int *x, int *y);
extern u32 func_ov000_021bda0c(void);

int func_ov011_022670ec(void) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;
    u32 row = data_ov011_0227c6c8.unkd74_1;
    u32 column = data_ov011_0227c6c8.unkd74_5;

    if (row == 2) {
        UnkStruct_0226c00c sizes = data_ov011_0226c00c;
        int touchX;
        int touchY;
        int x;
        int y;
        int width;
        int height;

        func_ov011_0226a324(row, column, &x, &y, &width, &height);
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

            if (func_ov000_021bda0c() != 0 && touchX >= x + width && touchX < x + width * 2 && touchY >= y &&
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
