#include "../game/angle_tables.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct ScriptObjectState ScriptObjectState;

extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int ScriptObject_WriteLocalValue(ScriptObjectState *object, int index, u32 value);
extern int func_02020154(int index, int value);

int func_0201ff64(ScriptObjectState *object, int operation, int index, int value) {
    int left = ScriptObject_ReadOperand(object, 1, index);

    switch (operation) {
    case 0: value = (u32)left + value; break;
    case 1: value = left - value; break;
    case 2: value = (u32)left * value; break;
    case 3: value = left / value; break;
    case 4: value = left % value; break;
    case 5: value = (u32)left & value; break;
    case 6: value = (u32)left | value; break;
    case 7: value = (u32)left ^ value; break;
    case 8: value = 0; break;
    case 9:
        if (value < 0) {
            value = -value;
        }
        break;
    case 10: {
        int digits = 1;
        if (value < 0) {
            value = -value;
        }
        while (value >= 10) {
            value /= 10;
            digits++;
        }
        value = digits;
        break;
    }
    case 11: value = gSinCosTable[((u16)(value << 8) >> 4) * 2 + 1] >> 4; break;
    case 12: value = gSinCosTable[((u16)(value << 8) >> 4) * 2] >> 4; break;
    default: return 0;
    }
    if (index >= 0x20) {
        ScriptObject_WriteLocalValue(object, index - 0x20, value);
    } else {
        func_02020154(index, value);
    }
    return 1;
}
