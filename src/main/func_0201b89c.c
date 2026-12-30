typedef unsigned short u16;

typedef struct {
    char pad0[0x14];
    u16 layer : 4;
} LayerObject;

extern int data_021883b8;
extern int data_021883bc;

int func_0201b89c(LayerObject *object) {
    switch (object->layer) {
    case 4: return data_021883b8;
    case 9: return data_021883bc;
    }
    return 0;
}
