typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x480];
    u16 unk480;
    char pad482[2];
    u32 unk484;
    u32 unk488_0 : 1;
} UnkStruct_02019a88;

extern UnkStruct_02019a88 *func_02019a88(void);

void func_020180c8(void) {
    UnkStruct_02019a88 *work = func_02019a88();

    if (work->unk488_0) return;
    work->unk484 = work->unk480;
}
