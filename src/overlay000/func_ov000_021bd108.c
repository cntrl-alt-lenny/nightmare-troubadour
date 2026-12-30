typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    char pad8[0xa4];
    u16 unkAC[1];
} Object;

extern int func_ov000_021bc994(int id);
extern int func_ov000_021bcdf0(int id, int index);
extern u32 func_ov000_021bc8bc(int id, int index);

void func_ov000_021bd108(Object *obj) {
    int i;
    int j;
    int card;
    int count;

    obj->unk4 = 0;
    for (i = 0; i < func_ov000_021bc994(4); i++) {
        card = func_ov000_021bcdf0(4, i);
        count = func_ov000_021bc8bc(4, i);
        for (j = 0; j < count; j++) {
            obj->unkAC[obj->unk4++] = card;
        }
    }
}
