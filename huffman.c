#include "huffman.h"
#include <stdlib.h>
void init_freq_table(FreqTable* ft){
    int i;
    for(i=0;i<256;i++)
        ft->freq[i] = 0;
}
int count_freq(FILE* file, FreqTable* ft){
    int ch;
    while((ch = fgetc(file)) != EOF)
        ft->freq[(uint8_t)ch]++;
    return 0;
}
HuffNode* create_node(uint8_t ch, uint64_t freq, HuffNode* l, HuffNode* r){
    HuffNode* n = (HuffNode*)malloc(sizeof(HuffNode));
    n->ch = ch;
    n->freq = freq;
    n->left = l;
    n->right = r;
    return n;
}
int compare_nodes(const void* a, const void* b){
    uint64_t fa = (*(HuffNode**)a)->freq;
    uint64_t fb = (*(HuffNode**)b)->freq;
    if(fa < fb) return -1;
    if(fa > fb) return 1;
    return 0;
}
HuffNode* build_huffman_tree(FreqTable* ft){
    HuffNode* nodes[256];
    int node_count = 0;
    int i;
    for(i=0;i<256;i++){
        if(ft->freq[i]>0)
            nodes[node_count++] = create_node((uint8_t)i, ft->freq[i], NULL, NULL);
    }
    if(node_count == 1)
       return create_node(0,0,nodes[0],NULL);

    while(node_count>1){
        qsort(nodes, node_count, sizeof(HuffNode*), compare_nodes);
        HuffNode* left = nodes[0];
        HuffNode* right = nodes[1];
        HuffNode* p = create_node(0, left->freq+right->freq, left, right);
        nodes[0] = p;
        for(i=1;i<node_count-1;i++)
            nodes[i] = nodes[i+1];
        node_count--;
    }
    return nodes[0];
}
void build_code_table(HuffNode* root, CodeTable ct, uint8_t* code, uint8_t len){
    int i;
    if(root->left==NULL && root->right==NULL){
        for(i=0;i<len;i++)
            ct[root->ch].code[i] = code[i];
        ct[root->ch].length = len;
        return;
    }
    if(root->left){
        code[len] = 0;
        build_code_table(root->left, ct, code, len+1);
    }
    if(root->right){
        code[len] = 1;
        build_code_table(root->right, ct, code, len+1);
    }
}
void free_huffman_tree(HuffNode* root){
    if(!root) return;
    free_huffman_tree(root->left);
    free_huffman_tree(root->right);
    free(root);
}
