typedef unsigned int u32;

typedef struct {
    char pad0[0x12c];
    u32 unk12c_0 : 10;
    u32 phase : 8;
    u32 unk12c_18 : 2;
    u32 waitsForKey : 1;
    u32 choice : 4;
    u32 unk12c_25 : 7;
    u32 unk130_0 : 8;
    u32 menuPhase : 8;
    u32 unk130_16 : 1;
    u32 open : 1;
    u32 unk130_18 : 14;
} Story;

extern Story data_ov000_0225cf5c;

int func_ov000_021c00ac(void) {
    Story *story = &data_ov000_0225cf5c;
    return data_ov000_0225cf5c.phase != 0 && story->phase != 0xff;
}
