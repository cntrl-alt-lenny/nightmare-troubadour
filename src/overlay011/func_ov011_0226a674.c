typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9[0xb];
} Ov000Item;

typedef struct {
    u8 pad0[0x1d74];
    u32 unk1d74_0 : 1;
    u32 unk1d74_1 : 4;
    u32 unk1d74_5 : 4;
    u32 unk1d74_9 : 23;
} UnkStruct_0227b6c8;

extern UnkStruct_0227b6c8 data_ov011_0227b6c8;
extern Ov000Item data_ov011_0227d97c[];
extern char *func_ov000_021b6458(Ov000Item *self);
extern void func_ov000_021b643c(Ov000Item *item);

int func_ov011_0226a674(void)
{
    UnkStruct_0227b6c8 *ptr;
    Ov000Item *item;
    u32 i;
    int result;

    result = 0;
    ptr = &data_ov011_0227b6c8;
    item = data_ov011_0227d97c;
    for (i = 0; i < 6; i++, item++) {
        if (func_ov000_021b6458(item)) {
            func_ov000_021b643c(item);
            switch (i) {
            case 0:
                ptr->unk1d74_1 = 2;
                ptr->unk1d74_5 = 0;
                result = 1;
                break;
            case 1:
                ptr->unk1d74_1 = 3;
                ptr->unk1d74_5 = 0;
                result = 1;
                break;
            case 2:
                ptr->unk1d74_1 = 4;
                ptr->unk1d74_5 = 0;
                result = 1;
                break;
            case 3:
                ptr->unk1d74_1 = 0;
                ptr->unk1d74_5 = 0;
                result = 1;
                break;
            case 4:
                ptr->unk1d74_1 = 0;
                ptr->unk1d74_5 = 0;
                result = 1;
                break;
            case 5:
                ptr->unk1d74_1 = 1;
                ptr->unk1d74_5 = 0;
                result = 1;
                break;
            }
        }
        if (result) {
            break;
        }
    }
    return result;
}
