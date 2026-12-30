#include "../game/ov020_chain_state.h"
#include "../game/ov020_player_types.h"
#include "../game/ov020_turn_view.h"

extern int Card_IsMonster(int id);

int func_ov020_0221e5f0(int side, int card) {
    u32 i;

    for (i = 0; i < gOv020_Chain.eventCount; i++) {
        switch (gOv020_Chain.events[i]) {
        case 1:
            return gOv020_PlayerTypes[side] == 1;
        case 2:
            switch (card) {
            case 0x131e:
            case 0x15ad:
            case 0x15f0:
                return 1;
            }
            break;
        case 3:
            switch (card) {
            case 0x1358:
            case 0x1472:
            case 0x17fc:
                return 1;
            }
            break;
        case 4:
            switch (card) {
            case 0x1472:
                return 1;
            }
            break;
        case 6:
            switch (card) {
            case 0x124f:
            case 0x1250:
            case 0x12cd:
            case 0x12e4:
            case 0x13fa:
            case 0x1518:
            case 0x1572:
            case 0x15f3:
            case 0x15f8:
            case 0x16e0:
                return 1;
            }
            if (Card_IsMonster(card) != 0) {
                return 1;
            }
            break;
        case 7:
            switch (card) {
            case 0x124f:
            case 0x1250:
            case 0x12cd:
            case 0x12e4:
            case 0x13fa:
            case 0x1518:
            case 0x1572:
            case 0x15f8:
            case 0x16e0:
                return 1;
            }
            if (Card_IsMonster(card) != 0) {
                return 1;
            }
            break;
        case 8:
            switch (card) {
            case 0x12cd:
            case 0x13fa:
            case 0x140f:
            case 0x1518:
            case 0x15f8:
            case 0x16e0:
            case 0x18d8:
            case 0x18dc:
                return 1;
            }
            if (Card_IsMonster(card) != 0) {
                return 1;
            }
            break;
        case 11:
            switch (card) {
            case 0x12d7:
                return 1;
            }
            break;
        case 9:
            switch (card) {
            case 0x140f:
                return 1;
            }
            break;
        case 16:
            switch (card) {
            case 0x1352:
            case 0x135a:
                return 1;
            }
            break;
        case 18:
        case 19:
            return 1;
        case 24:
            switch (card) {
            case 0x134e:
                return 1;
            }
            break;
        case 25:
            switch (card) {
            case 0x1353:
            case 0x151c:
                return 1;
            }
            break;
        case 27:
            switch (card) {
            case 0x134b:
            case 0x134c:
            case 0x134d:
            case 0x135b:
            case 0x15b5:
                return 1;
            }
            break;
        case 29:
            switch (card) {
            case 0x1354:
                return 1;
            }
            break;
        case 5:
            if (gOv020_PlayerTypes[side] == 1) {
                return 1;
            }
            return side != data_ov020_0227fc6c.turnPlayer;
        case 23:
            if (side != data_ov020_0227fc6c.turnPlayer && card == 0x12f3) {
                return 1;
            }
            break;
        case 13:
        case 14:
        case 15:
        case 20:
        case 21:
        case 22:
            return 1;
        }
    }
    return 0;
}
