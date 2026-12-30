typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa50];
    int unka50;
    int unka54;
} Unk_0228204c;

extern Unk_0228204c data_ov020_0228204c;
extern u8 data_ov020_02282aa8[];
extern void Ov020_CopyDuelBytes(void *dst, const void *src, unsigned int size);
extern void func_ov020_0223908c(void);

void func_ov020_02239010(int player, int kind, const void *values, int count) {
    data_ov020_0228204c.unka50 = player;
    data_ov020_0228204c.unka54 = kind;
    if (count > 8) {
        count = 8;
    }
    Ov020_CopyDuelBytes(data_ov020_02282aa8, values, count * sizeof(u16));
    func_ov020_0223908c();
}
