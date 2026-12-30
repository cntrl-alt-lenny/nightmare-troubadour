typedef unsigned char u8;

typedef struct {
    u8 pad0[0x450];
    int unk450;
    int unk454;
} Ov000State;

extern Ov000State data_ov015_0226b4a8;
extern int func_ov015_02264470(int, int);

int func_ov015_022654e4(void) {
    int dist = func_ov015_02264470(data_ov015_0226b4a8.unk450, data_ov015_0226b4a8.unk454);
    int level = 0;

    if (dist < 0x2000) {
        level = 3;
    } else if (dist < 0x1e000) {
        level = 2;
    } else if (dist < 0x50000) {
        level = 1;
    }
    return level;
}
