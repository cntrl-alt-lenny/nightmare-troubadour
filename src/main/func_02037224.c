typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct AnmObj {
    char pad0[8];
    u8 *unk8;
    char padC[4];
    struct AnmObj *next;
    char pad14[4];
    u8 unk18;
    u8 unk19;
    u16 unk1A[1];
} AnmObj;

typedef struct Unk02037224 {
    char pad0[8];
    AnmObj *unk8;
    char padC[4];
    AnmObj *unk10;
    char pad14[4];
    AnmObj *unk18;
    char pad1C[0x20];
    u32 unk3C[2];
    u32 unk44[2];
    u32 unk4C[2];
} Unk02037224;

extern void func_020372c0(u32 *bits, AnmObj *obj);
extern void func_02037338(AnmObj **list, AnmObj *obj);

void func_02037224(Unk02037224 *render, AnmObj *obj) {
    switch (obj->unk8[0]) {
    case 'M':
        func_020372c0(render->unk3C, obj);
        func_02037338(&render->unk8, obj);
        return;
    case 'J':
        func_020372c0(render->unk44, obj);
        func_02037338(&render->unk10, obj);
        return;
    case 'V':
        func_020372c0(render->unk4C, obj);
        func_02037338(&render->unk18, obj);
        return;
    }
}
