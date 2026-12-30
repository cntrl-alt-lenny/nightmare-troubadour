#include "../game/library_objects.h"
#include "game/types.h"

int func_02038cbc(const G3dDictionary *dict, const G3dResName *name) {
    const G3dDictEntries *header;
    const G3dResName *entry;
    if (dict->entryCount < 16) {
        u32 i;
        u32 val0 = name->words[0];
        u32 val1 = name->words[1];
        u32 val2 = name->words[2];
        u32 val3 = name->words[3];

        for (i = 0; i < dict->entryCount; i++) {
            header = (const G3dDictEntries *)((const u8 *)dict + dict->entriesOffset);
            entry = (const G3dResName *)((const u8 *)header + header->namesOffset) + i;
            if (entry->words[0] == val0 && entry->words[1] == val1 &&
                entry->words[2] == val2 && entry->words[3] == val3) {
                return i;
            }
        }
    } else {
        const G3dDictNode *nodes = dict->nodes;
        const G3dDictNode *parent = nodes;
        const G3dDictNode *node;
        u32 index;

        if (parent->child[0] != 0) {
            node = &nodes[parent->child[0]];
            while (parent->testBit > node->testBit) {
                parent = node;
                node = &nodes[parent->child[(name->words[parent->testBit >> 5] >> (parent->testBit & 31)) & 1]];
            }
            header = (const G3dDictEntries *)((const u8 *)dict + dict->entriesOffset);
            index = node->entryIndex;
            entry = (const G3dResName *)((const u8 *)header + header->namesOffset) + index;
            if (entry->words[0] == name->words[0] && entry->words[1] == name->words[1] &&
                entry->words[2] == name->words[2] && entry->words[3] == name->words[3]) {
                return index;
            }
        }
    }
    return -1;
}
