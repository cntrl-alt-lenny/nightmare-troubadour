typedef unsigned char u8;

typedef struct AnmObj {
    u8 pad0[0x10];
    struct AnmObj *next;
    u8 pad14[4];
    u8 unk18;
} AnmObj;

void func_02037338(AnmObj **list, AnmObj *obj) {
    AnmObj *cur;
    AnmObj *next;
    AnmObj *last;

    cur = *list;
    if (cur == 0) {
        *list = obj;
        return;
    }
    next = cur->next;
    if (next == 0) {
        if (cur->unk18 > obj->unk18) {
            last = obj;
            while (last->next != 0) {
                last = last->next;
            }
            last->next = cur;
            *list = obj;
        } else {
            cur->next = obj;
        }
        return;
    }
    while (next != 0) {
        if (next->unk18 >= obj->unk18) {
            last = obj;
            while (last->next != 0) {
                last = last->next;
            }
            cur->next = obj;
            last->next = next;
            return;
        }
        cur = next;
        next = next->next;
    }
    cur->next = obj;
}
