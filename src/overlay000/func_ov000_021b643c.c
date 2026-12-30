typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 2;
    u32 chosen : 1;
    u32 state : 4;
    u32 unk0_7 : 25;
    u8 pad4[4];
    u32 unk8_0 : 17;
    u32 cleared : 1;
    u32 unk8_18 : 14;
} Ov000Button;

void func_ov000_021b643c(Ov000Button *button) {
    button->chosen = 0;
    button->cleared = 1;
}
