typedef int BOOL;
typedef unsigned short u16;

typedef struct {
    char pad0[0x44];
    u16 unk44;
} Unk02094c60;

typedef struct {
    char pad0[0xc];
    int unkc;
    int unk10;
} Unk021beb4c;

extern Unk02094c60 data_02094c60;

extern BOOL func_02006590(void);
extern int Script_GetSharedValue(int index);
extern void func_020202fc(int, int);
extern int func_ov008_021b69e8(Unk021beb4c *arg0);

int func_ov008_021b6ad0(Unk021beb4c *arg0) {
    u16 keys = data_02094c60.unk44;

    if (arg0->unkc == 0) {
        if ((keys & 3) || func_02006590()) {
            func_020202fc(0, Script_GetSharedValue(0) | 1);
        }
    }
    if (arg0->unkc > 0) {
        arg0->unkc--;
    }
    if (arg0->unk10 >= 0) {
        arg0->unk10++;
        if (arg0->unk10 > 100) {
            arg0->unk10 = 100;
        }
        func_ov008_021b69e8(arg0);
    }
    return 1;
}
