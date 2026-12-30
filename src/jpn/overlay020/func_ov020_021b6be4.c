#include "../game/ov020_duel.h"
#include "../game/ov020_list.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

/* One player's cards; the rows of the two players are 0x7cc bytes apart. */
typedef struct {
    Ov020CardWord cards[80];
    char pad140[sizeof(Ov020Player) - 80 * sizeof(Ov020CardWord)];
} Ov020DeckRow;

typedef struct {
    Ov020CardWord cards[15];
    char pad3c[sizeof(Ov020Player) - 15 * sizeof(Ov020CardWord)];
} Ov020ExtraRow;

typedef struct {
    Ov020CardWord cards[95];
    char pad17c[sizeof(Ov020Player) - 95 * sizeof(Ov020CardWord)];
} Ov020GraveOrRemovedRow;

extern const u8 data_ov020_0227b6e0[];
extern const u8 data_ov020_0227b6e8[];
extern const char data_ov020_0227b6f4[];
extern const u8 data_ov020_0227b6f8[];
extern const u8 data_ov020_0227b700[];
extern const u8 data_ov020_0227b708[];
extern const u8 data_ov020_0227b70c[];
extern const u8 data_ov020_0227b714[];
extern const u8 data_ov020_0227b71c[];
extern const u8 data_ov020_0227b728[];
extern const u8 data_ov020_0227b734[];
extern const u8 data_ov020_0227b740[];
extern const u8 data_ov020_0227b74c[];
extern const u8 data_ov020_0227b758[];
extern const u8 data_ov020_0227b764[];
extern const u8 data_ov020_0227b76c[];
extern const u8 data_ov020_0227b778[];
extern const u8 data_ov020_0227b788[];
extern const u8 data_ov020_0227b794[];
extern const u8 data_ov020_0227b79c[];
extern const u8 data_ov020_0227b7a8[];
extern const u8 data_ov020_0227b7b4[];
extern const u8 data_ov020_0227b7c0[];
extern const u8 data_ov020_0227b7c8[];
extern Ov020DeckRow data_ov020_0227ec64[];
extern Ov020ExtraRow data_ov020_0227eda4[];
extern Ov020GraveOrRemovedRow data_ov020_0227ede0[];
extern Ov020GraveOrRemovedRow data_ov020_0227ef5c[];

extern int strncmp(const unsigned char *left, const unsigned char *right, unsigned int count);
extern int sscanf(const char *src, const char *format, ...);
extern Ov020CardWord func_ov020_021b7458(int player, int id);

int func_ov020_021b6be4(const char *line) {
    switch (line[0]) {
    case '[':
        if (strncmp((const u8 *)line, data_ov020_0227b6e0, 5) == 0) {
            return 1;
        }
        break;
    case 'P':
        if (strncmp((const u8 *)line, data_ov020_0227b6e8, 8) == 0) {
            int player = line[8] - '0';
            int value;

            sscanf(&line[10], data_ov020_0227b6f4, &value);
            gOv020_Duel.players[player & 1].lifePoints = value;
        } else if (strncmp((const u8 *)line, data_ov020_0227b6f8, 5) == 0) {
            switch (line[6]) {
            case 'D':
                data_ov020_0227f9cc.turnStep = 1;
                break;
            case 'S':
                data_ov020_0227f9cc.turnStep = 2;
                break;
            case 'M':
                data_ov020_0227f9cc.turnStep = 3;
                break;
            case 'B':
                data_ov020_0227f9cc.turnStep = 4;
                break;
            case 'E':
                data_ov020_0227f9cc.turnStep = 6;
                break;
            }
        }
        break;
    case 'C':
        if (strncmp((const u8 *)line, data_ov020_0227b700, 6) == 0) {
            switch (line[6]) {
            case 'H': {
                int player = line[10] - '0';

                if (line[11] != '=') {
                    int id;

                    sscanf(&line[16], data_ov020_0227b6f4, &id);
                    data_ov020_0227ec64[player & 1].cards[gOv020_Duel_DeckCount[player & 1].value] =
                            func_ov020_021b7458(player, id);
                    gOv020_Duel_DeckCount[player & 1].value++;
                    gOv020_HandCounts[player & 1].value++;
                }
                break;
            }
            case 'D': {
                int player = line[10] - '0';

                if (line[11] != '=') {
                    int id;

                    sscanf(&line[16], data_ov020_0227b6f4, &id);
                    data_ov020_0227ec64[player & 1].cards[gOv020_Duel_DeckCount[player & 1].value] =
                            func_ov020_021b7458(player, id);
                    gOv020_Duel_DeckCount[player & 1].value++;
                }
                break;
            }
            case 'F': {
                int player = line[12] - '0';

                if (line[13] != '=') {
                    int id;

                    sscanf(&line[18], data_ov020_0227b6f4, &id);
                    data_ov020_0227eda4[player & 1].cards[gOv020_ExtraCounts[player & 1].value] =
                            func_ov020_021b7458(player, id);
                    gOv020_ExtraCounts[player & 1].value++;
                }
                break;
            }
            case 'E': {
                int player = line[13] - '0';

                if (line[14] != '=') {
                    int id;

                    sscanf(&line[19], data_ov020_0227b6f4, &id);
                    data_ov020_0227ef5c[player & 1].cards[gOv020_RemovedCounts[player & 1].value] =
                            func_ov020_021b7458(player, id);
                    gOv020_RemovedCounts[player & 1].value++;
                }
                break;
            }
            case 'G':
                if (line[7] == 'r') {
                    int player = line[11] - '0';

                    if (line[12] != '=') {
                        int id;

                        sscanf(&line[17], data_ov020_0227b6f4, &id);
                        data_ov020_0227ede0[player & 1].cards[gOv020_Duel_GraveCount[player & 1].value] =
                                func_ov020_021b7458(player, id);
                        gOv020_Duel_GraveCount[player & 1].value++;
                    }
                } else {
                    int player = line[10] - '0';
                    int slot;

                    sscanf(&line[12], data_ov020_0227b6f4, &slot);
                    if (strncmp((const u8 *)&line[15], data_ov020_0227b708, 1) == 0) {
                        Ov020Slot *entry = Ov020_GetSlot(player, slot);
                        int id;

                        sscanf(&line[16], data_ov020_0227b6f4, &id);
                        entry->card.id = id;
                    } else if (strncmp((const u8 *)&line[15], data_ov020_0227b70c, 5) == 0) {
                        Ov020Slot *entry = Ov020_GetSlot(player, slot);
                        int value;

                        sscanf(&line[21], data_ov020_0227b6f4, &value);
                        entry->faceUp = value;
                    } else if (strncmp((const u8 *)&line[15], data_ov020_0227b714, 5) == 0) {
                        Ov020Slot *entry = Ov020_GetSlot(player, slot);
                        int value;

                        sscanf(&line[21], data_ov020_0227b6f4, &value);
                        entry->battlePosition = value;
                    }
                }
                break;
            }
        }
        break;
    case 'E':
        if (strncmp((const u8 *)line, data_ov020_0227b71c, 8) == 0 && line[8] != '=') {
            Ov020Node *node;
            int index;

            sscanf(&line[8], data_ov020_0227b6f4, &index);
            node = &data_ov020_0227fb74[index + 1];
            gOv020_CardList.count =
                    gOv020_CardList.count > index + 1 ? gOv020_CardList.count : index + 1;
            if (strncmp((const u8 *)&line[12], data_ov020_0227b728, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b6f4, &value);
                node->pair = (u8)value | ((u8)(node->pair >> 8) << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b734, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b6f4, &value);
                node->pair = (u8)node->pair | ((u8)value << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b740, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b6f4, &value);
                node->pair = value;
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b74c, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b6f4, &value);
                node->value = (u8)value | ((u8)(node->value >> 8) << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b758, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b6f4, &value);
                node->value = (u8)node->value | ((u8)value << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b764, 4) == 0) {
                if (strncmp((const u8 *)&line[17], data_ov020_0227b76c, 10) == 0) {
                    node->kind = 1;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b778, 12) == 0) {
                    node->kind = 2;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b788, 8) == 0) {
                    node->kind = 3;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b794, 7) == 0) {
                    node->kind = 5;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b79c, 9) == 0) {
                    node->kind = 6;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b7a8, 10) == 0) {
                    node->kind = 7;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b7b4, 9) == 0) {
                    node->kind = 10;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b7c0, 5) == 0) {
                    node->kind = 11;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227b7c8, 8) == 0) {
                    node->kind = 13;
                }
            }
        }
        break;
    }
    return 0;
}
