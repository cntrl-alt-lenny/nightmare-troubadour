typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
} Unk021bda0c;

extern void func_ov004_021bd7c8(Unk021bda0c *self);
extern void func_ov004_021bd4e0(Unk021bda0c *self);
extern int func_0201edf0(Script *script);

int func_ov004_021bda0c(Unk021bda0c *self) {
    switch (self->state) {
    case 0:
        if (self->timer == 3) {
            func_ov004_021bd7c8(self);
            self->state = 1;
            self->timer = 0;
        }
        break;
    case 1:
        func_ov004_021bd4e0(self);
        if (func_0201edf0(self->script) == 0) {
            self->script = 0;
            self->state = 2;
            self->timer = 0;
        }
        break;
    case 2:
        return 0;
    }
    self->timer++;
    return 1;
}
