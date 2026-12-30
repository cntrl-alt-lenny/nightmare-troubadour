typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0xa50];
    int unka50;
    int unka54;
} Unk_0228204c;

typedef struct {
    u8 pad0[0x5c];
    u16 unk5c[2];
} Unk_02282a4c;

extern Unk_0228204c data_ov020_0228204c;
extern Unk_02282a4c data_ov020_02282a4c;
extern void func_ov020_0223908c(void);

void Ov020_StartPlayerRequest(int player, int kind, u16 first, u16 second) {
    data_ov020_0228204c.unka50 = player;
    data_ov020_0228204c.unka54 = kind;
    data_ov020_02282a4c.unk5c[0] = first;
    data_ov020_02282a4c.unk5c[1] = second;
    func_ov020_0223908c();
}
