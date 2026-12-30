typedef unsigned int u32;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 29;
    char pad8[0xc58];
    u32 unkc60;
} Struct_02096fa8;

typedef struct {
    char pad0[0x898];
    int unk898_0 : 8;
    u32 unk898_8 : 20;
    u32 unk898_28 : 1;
    u32 unk898_29 : 1;
    u32 unk898_30 : 1;
    u32 unk898_31 : 1;
} Ov016Work;

typedef struct {
    char pad0[0x3c];
} Struct_02027eb8;

typedef struct {
    char pad0[0xc];
} Struct_02026c5c;

extern Struct_02096fa8 data_02096fa8;
extern Ov016Work data_ov016_02269080;
extern void func_02027eb8(Struct_02027eb8 *arg0);
extern void func_02027d90(int arg0);
extern void func_02026c5c(Struct_02026c5c *arg0);
extern void func_02026b9c(int arg0);
extern void func_02019a50(void);
extern int func_02027984(int arg0, int *cards, int max);
extern int func_020274c8(int arg0);
extern void func_02019a28(int arg0);
extern int func_020199d4(void);
extern void func_02027bd4(void);
extern void func_02026ad0(void);

void func_ov016_02260578(void) {
    Ov016Work *work = &data_ov016_02269080;
    int cards[60];
    Struct_02027eb8 unk14;
    Struct_02026c5c unk50;
    int i;

    func_02027eb8(&unk14);
    func_02027d90(-1);
    func_02026c5c(&unk50);
    func_02026b9c(data_02096fa8.unk4_0);
    func_02019a50();
    for (i = 0; i < 20; i++) {
        int j;
        int count;
        int owned;
        int percent;
        int complete;
        u32 mask = 1 << i;
        int unlocked = (mask & data_02096fa8.unkc60) ? 1 : 0;

        count = func_02027984(i + 1, cards, 60);
        owned = 0;
        for (j = 0; j < count; j++) {
            if (func_020274c8(cards[j]) != 0) {
                owned++;
            }
        }
        percent = count == 0 ? 0 : owned * 100 / count;
        complete = percent >= 80 ? 1 : 0;
        if (unlocked == 0 && complete != 0) {
            data_02096fa8.unkc60 |= mask;
            func_02019a28(i + 1);
        }
    }
    work->unk898_30 = func_020199d4();
    func_02027bd4();
    func_02026ad0();
}
