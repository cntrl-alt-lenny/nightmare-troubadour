typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 val[4];
} ResName;

typedef struct {
    u8 refBit;
    u8 next[2];
    u8 entry;
} TreeNode;

typedef struct {
    u8 unk0;
    u8 count;
    u16 unk2;
    u16 unk4;
    u16 entryOffset;
    TreeNode nodes[];
} ResDict;

typedef struct {
    u16 unk0;
    u16 nameOffset;
} EntryHeader;

int func_0203ae08(const ResDict *dict, const ResName *name) {
    const EntryHeader *header;
    const ResName *entry;
    if (dict->count < 16) {
        u32 i;
        u32 val0 = name->val[0];
        u32 val1 = name->val[1];
        u32 val2 = name->val[2];
        u32 val3 = name->val[3];

        for (i = 0; i < dict->count; i++) {
            header = (const EntryHeader *)((const u8 *)dict + dict->entryOffset);
            entry = (const ResName *)((const u8 *)header + header->nameOffset) + i;
            if (entry->val[0] == val0 && entry->val[1] == val1 &&
                entry->val[2] == val2 && entry->val[3] == val3) {
                return i;
            }
        }
    } else {
        const TreeNode *nodes = dict->nodes;
        const TreeNode *parent = nodes;
        const TreeNode *node;
        u32 index;

        if (parent->next[0] != 0) {
            node = &nodes[parent->next[0]];
            while (parent->refBit > node->refBit) {
                parent = node;
                node = &nodes[parent->next[(name->val[parent->refBit >> 5] >> (parent->refBit & 31)) & 1]];
            }
            header = (const EntryHeader *)((const u8 *)dict + dict->entryOffset);
            index = node->entry;
            entry = (const ResName *)((const u8 *)header + header->nameOffset) + index;
            if (entry->val[0] == name->val[0] && entry->val[1] == name->val[1] &&
                entry->val[2] == name->val[2] && entry->val[3] == name->val[3]) {
                return index;
            }
        }
    }
    return -1;
}
