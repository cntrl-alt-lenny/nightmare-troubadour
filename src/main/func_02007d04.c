typedef unsigned char u8;

typedef struct {
    char pad0[0x4b8];
    int unk4b8;
} Struct_02096fa8;

extern u8 data_0206097c[];
extern Struct_02096fa8 data_02096fa8;

extern int func_02007cd0(int index, int bit);
extern unsigned char func_02007704(int id);

int func_02007d04(int id) {
    if (func_02007cd0(1, data_0206097c[id - 1] - 1) == 0) {
        switch (id) {
        case 1:
            if (data_02096fa8.unk4b8 == 10 && (func_02007704(id) & 1)) {
                return 1;
            }
            return 0;
        case 3:
            if (data_02096fa8.unk4b8 == 10 && (func_02007704(id) & 2)) {
                return 1;
            }
            return 0;
        case 8:
            if (data_02096fa8.unk4b8 == 10 && (func_02007704(id) & 4)) {
                return 1;
            }
            return 0;
        default:
            return 1;
        }
    }
    return 0;
}
