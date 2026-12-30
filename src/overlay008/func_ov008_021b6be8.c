typedef struct Script Script;

typedef struct {
    Script *script;
    int state;
    int timer;
    int unkc;
    int unk10;
    int unk14;
} Unk021beb4c;

extern int func_ov008_021b6b60(Unk021beb4c *arg0);
extern int func_ov008_021b6980(Unk021beb4c *arg0, int show);
extern int func_ov008_021b68e8(Unk021beb4c *arg0);
extern int func_ov008_021b670c(Unk021beb4c *arg0);
extern int func_ov008_021b6ad0(Unk021beb4c *arg0);
extern int Script_GetSharedValue(int index);
extern int Script_IsOpen(Script *script);

int func_ov008_021b6be8(Unk021beb4c *arg0) {
    switch (arg0->state) {
    case 0:
        if (arg0->timer == 3) {
            func_ov008_021b6b60(arg0);
            arg0->unkc = 480;
            arg0->state = 2;
            arg0->timer = 0;
        }
        break;
    case 2:
        if (arg0->timer == 300) {
            func_ov008_021b6980(arg0, 1);
            func_ov008_021b68e8(arg0);
            func_ov008_021b670c(arg0);
            arg0->unk10 = 0;
        }
        func_ov008_021b6ad0(arg0);
        if (Script_GetSharedValue(0) & 1) {
            arg0->state = 3;
            arg0->timer = 0;
        }
        break;
    case 3:
        if (arg0->timer == 25) {
            func_ov008_021b6980(arg0, 0);
        }
        if (Script_IsOpen(arg0->script) == 0) {
            arg0->script = 0;
            arg0->state = 4;
            arg0->timer = 0;
        }
        break;
    case 4:
        return 0;
    }
    arg0->timer++;
    return 1;
}
