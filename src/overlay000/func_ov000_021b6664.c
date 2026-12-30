typedef unsigned char u8;

typedef struct Ov000Button Ov000Button;

struct Ov000Button {
    u8 pad0[0x10];
    int (*draw)(Ov000Button *button);
};

void func_ov000_021b6664(Ov000Button *button, int (*draw)(Ov000Button *button)) {
    button->draw = draw;
}
