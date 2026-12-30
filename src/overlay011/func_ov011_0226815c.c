typedef unsigned char u8;

typedef struct {
    u8 pad0[0x2330];
    u8 unk2330;
} UnkStruct_0227b6c8;

extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern u8 data_ov011_0226bbc4[];
extern u8 data_ov011_0226bbc0[];

int func_ov011_0226815c(int row, int column, int index) {
    UnkStruct_0227b6c8 *ptr = &data_ov011_0227b6c8;

    switch (row) {
    case 0:
        return 0;
    case 1:
        if (column == 0) {
            return 0;
        }
        return (column - 1) % 3 * 3 + (column - 1) / 3 + 1;
    case 2:
        if (column == 0) {
            return 0;
        }
        switch (ptr->unk2330) {
        case 5:
            return column;
        case 6:
            if (index == 0) {
                return 0;
            }
            switch (column - 1) {
            case 0:
                if (index == 1) {
                    return 7;
                }
                return (index - 2) % 2 * 3 + (index - 2) / 2 + 1;
            case 1:
                if (index == 1) {
                    return 0x15;
                }
                return (index - 2) % 5 * 4 + (index - 2) / 5 + 1;
            case 2:
                return index;
            case 3:
                return index;
            }
            break;
        }
        break;
    case 3:
        return column != 0 ? data_ov011_0226bbc4[column - 1] : 7;
    case 4:
        return column != 0 ? data_ov011_0226bbc0[column - 1] : 7;
    }
    return 0;
}
