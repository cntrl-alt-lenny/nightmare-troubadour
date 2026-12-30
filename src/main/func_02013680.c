typedef struct {
    int unk0;
    int unk4;
    char pad8[4];
    int unkC;
    unsigned char unk10;
} UnkStruct_02019a88_3c0;

typedef struct {
    char pad0[0x3c0];
    UnkStruct_02019a88_3c0 unk3c0;
    char pad3d4[0xb8];
    int unk48c;
    char pad490[0x1c];
    int unk4ac;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);
extern void func_020189c8(int a);
extern int func_02019af8(void);
extern int func_020191d8(int id);
extern int func_ov000_021c402c(int row, int column);
extern int func_02018ce0(void);
extern int func_02019a70(int id, int index);
extern int func_0201379c(int row, int offset);
extern void func_02019208(int id);

void func_02013680(void) {
    UnkStruct_02019a88 *base = func_02019a88();
    UnkStruct_02019a88_3c0 *state = &base->unk3c0;
    int id;

    if (state->unkC & 0x3000) {
        id = state->unk10;
        func_020189c8(id);
    } else {
        id = func_02019af8();
    }

    if (func_020191d8(id) != 0 && (state->unkC & 0x1000) == 0) {
        state->unk0 = func_ov000_021c402c(id, 1);
        if (state->unk0 == 0 || func_02019a70(id, func_02018ce0()) != 0) {
            state->unk0 = func_0201379c(id, 0);
        }
        func_02019208(id);
        state->unk10 = id;
        func_020189c8(id);
        return;
    }

    if (state->unkC & 0x1000) {
        state->unk0 = func_ov000_021c402c(id, 0x13);
        if (func_020191d8(id) != 0) {
            func_02019208(id);
        }
    } else {
        state->unk0 = func_0201379c(id, 0);
        state->unk10 = id;
    }

    if (state->unkC & 0x800) {
        state->unk4 = 1;
        base->unk4ac = 1;
        state->unk10 = id;
    }
}
