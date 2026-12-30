#include <nnsys/gfd.h>

extern PaletteManager data_021ab498;
extern void func_02032acc(VramNode **head);
typedef unsigned int u32;

extern VramNode *data_021ab49c;

extern VramNode *func_02032a7c(VramNode *nodes, u32 count);
extern int func_02032a08(VramNode **list, VramNode **freeList, u32 a, u32 b);

void func_02032e88(void) {
    data_021ab498.spare = func_02032a7c(data_021ab498.work, data_021ab498.workBytes / sizeof(VramNode));
    func_02032acc(&data_021ab498.head);
    func_02032a08(&data_021ab498.head, &data_021ab49c, 0, data_021ab498.bytes);
}
