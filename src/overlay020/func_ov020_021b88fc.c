typedef unsigned int u32;

typedef struct {
    int unk0;
    int mode;
    int unk8;
    u32 count;
} Ov020CardList;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 marked : 1;
    u32 unk0_15 : 17;
} Ov020CardWord;

extern Ov020CardList gOv020_CardList;
extern Ov020CardWord gOv020_CardListCards[];

extern void Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021b88fc(int text, int first, int second, int third, int fourth, u32 flags) {
    int values[4] = {first, second, third, fourth};
    int i;

    gOv020_CardList.count = 0;
    for (i = 0; i < 4; i++) {
        if (values[i] == 0) {
            break;
        }
        gOv020_CardListCards[i].id = values[i];
        gOv020_CardListCards[i].marked = (flags >> i) & 1;
        gOv020_CardList.count++;
    }
    gOv020_CardList.unk8 = 0;
    Ov020_StartScreenCommand(0x31, 3, text, 0);
}
