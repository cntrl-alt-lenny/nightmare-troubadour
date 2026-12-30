typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x100];
    int unk100;
    u32 unk104_0 : 1;
    u32 unk104_1 : 4;
    u32 unk104_5 : 27;
} Ov011_02279a78;

extern Ov011_02279a78 data_ov011_02279a78;
extern int func_ov011_02265b90(int value);

void func_ov011_02265468(void) {
    Ov011_02279a78 *data = &data_ov011_02279a78;
    int count = data->unk104_1;
    int done;

    if (count <= 0) {
        return;
    }
    done = 0;
    done |= func_ov011_02265b90(count);
    if (done == 1) {
        count = 0;
    } else {
        count++;
    }
    data->unk104_1 = (u8)count;
}
