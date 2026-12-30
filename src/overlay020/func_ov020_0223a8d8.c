typedef unsigned char u8;

typedef struct {
    u8 pad0[0xa50];
    int unka50;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;

int func_ov020_0223a8d8(int player, int area) {
    if (player != data_ov020_0228204c.unka50 && area == 11) {
        return 0x800;
    }
    return 0;
}
