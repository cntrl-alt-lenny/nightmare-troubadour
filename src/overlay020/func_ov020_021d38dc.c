typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Ov020Command {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
};

typedef struct {
    u8 pad0[0x300];
    u32 unk300;
    u8 pad304[0x38];
    u8 unk33c;
} Unk_0227ff30;

typedef struct {
    u8 pad0[0x34];
    struct Ov020Command unk34;
} Unk_02280230;

extern Unk_0227ff30 data_ov020_0227ff30;
extern Unk_02280230 data_ov020_02280230;
extern struct Ov020Command data_ov020_02280264;
extern void Ov020_StoreCommandStub(struct Ov020Command *unused0);

void func_ov020_021d38dc(u16 command, u16 a, u16 b, u16 c) {
    data_ov020_02280230.unk34.unk0 = command;
    data_ov020_02280230.unk34.unk2 = a;
    data_ov020_02280230.unk34.unk4 = b;
    data_ov020_02280230.unk34.unk6 = c;
    data_ov020_0227ff30.unk300 |= 0x80;
    data_ov020_0227ff30.unk33c = 0;
    Ov020_StoreCommandStub(&data_ov020_02280264);
}
