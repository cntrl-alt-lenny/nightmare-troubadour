typedef unsigned int u32;

typedef struct {
    u32 unk0_0 : 2;
    u32 chosen : 1;
    u32 state : 4;
    u32 unk0_7 : 25;
} Ov000Button;

int func_ov000_021b6420(Ov000Button *button) {
    return button->state == 1;
}
