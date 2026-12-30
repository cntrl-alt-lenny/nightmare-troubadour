typedef unsigned char u8;

typedef struct {
    u8 pad0[6];
    u8 animation;
    u8 frame;
} Ov000Button;

void func_ov000_021b666c(Ov000Button *button, int animation, int frame) {
    button->animation = animation;
    button->frame = frame;
}
