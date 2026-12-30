typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;

extern u8 data_02063470[][4];
extern u8 data_02063471[][4];
extern u8 data_02063472[][4];
extern u8 data_02063473[][4];

int func_0203b274(int *mtx, s16 *array3, s16 *array5, u32 info) {
    if (info & 0x8000) {
        int a;
        int b;
        int pivot;
        s16 *data;

        mtx[0] = mtx[1] = mtx[2] = mtx[3] = mtx[4] = mtx[5] = mtx[6] = mtx[7] = mtx[8] = 0;
        data = array3 + (info & 0x7fff) * 3;
        pivot = data[0] & 0xf;
        a = data[1];
        b = data[2];
        mtx[pivot] = (data[0] & 0x10) ? -0x1000 : 0x1000;
        mtx[data_02063470[pivot][0]] = a;
        mtx[data_02063471[pivot][0]] = b;
        if (data[0] & 0x20) {
            b = -b;
        }
        mtx[data_02063472[pivot][0]] = b;
        if (data[0] & 0x40) {
            a = -a;
        }
        mtx[data_02063473[pivot][0]] = a;
        return 0;
    } else {
        s16 *data = array5 + (info & 0x7fff) * 5;
        s16 bits;
        int value;

        value = data[4];
        bits = value & 7;
        mtx[4] = value >> 3;
        value = data[0];
        bits = (bits << 3) | (value & 7);
        mtx[0] = value >> 3;
        value = data[1];
        bits = (bits << 3) | (value & 7);
        mtx[1] = value >> 3;
        value = data[2];
        bits = (bits << 3) | (value & 7);
        mtx[2] = value >> 3;
        value = data[3];
        bits = (bits << 3) | (value & 7);
        mtx[3] = value >> 3;
        mtx[5] = (bits << 19) >> 19;
        return 1;
    }
}
