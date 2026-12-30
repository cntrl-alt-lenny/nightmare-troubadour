#include "../game/background_load.h"
typedef unsigned short u16;

extern int data_021869f8;
extern int data_021869fc;

int func_0201b6a0(GraphicsLoadRequest *object) {
    switch (object->layer) {
    case 4: return data_021869f8;
    case 9: return data_021869fc;
    }
    return 0;
}
