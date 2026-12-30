#include "game/background_load.h"
typedef unsigned short u16;

extern int data_021883b8;
extern int data_021883bc;

int func_0201b89c(GraphicsLoadRequest *object) {
    switch (object->layer) {
    case 4: return data_021883b8;
    case 9: return data_021883bc;
    }
    return 0;
}
