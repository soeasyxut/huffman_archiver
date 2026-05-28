#ifndef HUFFMAN_H
#define HUFFMAN_H
#include <stdint.h>
#include <stdio.h>
typedef struct{
    uint64_t freq[256];
} FreqTable;
typedef struct HuffNode {
    uint8_t ch;
    uint64_t freq;
    struct HuffNode* left;
    struct HuffNode* right;
} HuffNode;
typedef struct CodeEntry{
    uint8_t code[256];
    uint8_t length;
} 
CodeTable[256];
void init_freq_table(FreqTable* ft);
int count_freq(FILE* file, FreqTable* ft);
HuffNode* create_node(uint8_t ch, uint64_t freq, HuffNode* l, HuffNode* r);
int compare_nodes(const void* a, const void* b);
HuffNode* build_huffman_tree(FreqTable* ft);
void build_code_table(HuffNode* root, CodeTable ct, uint8_t* code, uint8_t len);
void free_huffman_tree(HuffNode* root);
#endif
