#include "archiver.h"
#include "huffman.h"
#include "bitio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
int compress_file(const char* in_path, const char* out_path){
    FILE* in = fopen(in_path,"rb");
    if(!in) return -1;
    fseek(in,0,SEEK_END);
    long sz = ftell(in);
    rewind(in);
    FreqTable ft;
    init_freq_table(&ft);
    count_freq(in,&ft);
    rewind(in);
    HuffNode* root = build_huffman_tree(&ft);
    CodeTable ct;
    uint8_t code_buf[256];
    build_code_table(root, ct, code_buf, 0);
    FILE* out = fopen(out_path,"wb");
    if(!out){fclose(in);free_huffman_tree(root);return -1;}
    fwrite(ft.freq,sizeof(uint64_t),256,out);
    BitWriter* w = bit_writer_init(out);
    int ch;
    while((ch=fgetc(in))!=EOF){
        int i;
        for(i=0;i<ct[(uint8_t)ch].length;i++)
            bit_write(w, ct[(uint8_t)ch].code[i]);
    }
    bit_writer_free(w);
    fclose(out);
    fclose(in);
    free_huffman_tree(root);
    return 0;
}
int decompress_file(const char* in_path, const char* out_path){
    FILE* in = fopen(in_path,"rb");
    if(!in) return -1;
    FreqTable ft;
    fread(ft.freq,sizeof(uint64_t),256,in);
    uint64_t total = 0;
    int i;
    for(i=0;i<256;i++) total+=ft.freq[i];
    HuffNode* root = build_huffman_tree(&ft);
    FILE* out = fopen(out_path,"wb");
    if(!out){fclose(in);free_huffman_tree(root);return -1;}
    BitReader* r = bit_reader_init(in);
    HuffNode* cur = root;
    uint64_t j;
    for(j=0;j<total;j++){
        while(cur->left || cur->right){
            uint8_t b = bit_read(r);
            cur = b ? cur->right : cur->left;
        }
        fputc(cur->ch, out);
        cur = root;
    }
    bit_reader_free(r);
    fclose(out);
    fclose(in);
    free_huffman_tree(root);
    return 0;
}
int compress_multiple_files(int file_cnt, char** files, const char* out_path){
    FILE* out = fopen(out_path,"wb");
    if(!out) return -1;
    uint32_t total = file_cnt;
    fwrite(&total,sizeof(uint32_t),1,out);
    FreqTable ft;
    init_freq_table(&ft);
    int i;
    for(i=0;i<file_cnt;i++){
        FILE* f = fopen(files[i],"rb");
        count_freq(f,&ft);
        fclose(f);
    }
    for(i=0;i<file_cnt;i++){
        const char* name = strrchr(files[i],'\\');
        if(!name) name = files[i]; else name++;
        FILE* f = fopen(files[i],"rb");
        fseek(f,0,SEEK_END);
        uint64_t sz = ftell(f);
        fclose(f);
        uint8_t len = strlen(name);
        fwrite(&len,1,1,out);
        fwrite(name,1,len,out);
        fwrite(&sz,sizeof(uint64_t),1,out);
    }
    fwrite(ft.freq,sizeof(uint64_t),256,out);
    HuffNode* root = build_huffman_tree(&ft);
    CodeTable ct;
    uint8_t code_buf[256];
    build_code_table(root, ct, code_buf, 0);
    BitWriter* w = bit_writer_init(out);
    for(i=0;i<file_cnt;i++){
        FILE* f = fopen(files[i],"rb");
        int ch;
        while((ch=fgetc(f))!=EOF){
            int j;
            for(j=0;j<ct[(uint8_t)ch].length;j++)
                bit_write(w, ct[(uint8_t)ch].code[j]);
        }
        fclose(f);
    }
    bit_writer_free(w);
    fclose(out);
    free_huffman_tree(root);
    return 0;
}
int decompress_multiple_files(const char* in_path, const char* out_path){
	system("mkdir output 2>nul");
    FILE* in = fopen(in_path,"rb");
    if(!in) return -1;
    uint32_t total;
    fread(&total,sizeof(uint32_t),1,in);
    char names[256][256];
    uint64_t sizes[256];
    uint64_t all = 0;
    uint32_t i;
    for(i=0;i<total;i++){
        uint8_t len;
        fread(&len,1,1,in);
        fread(names[i],1,len,in);
        names[i][len]=0;
        fread(&sizes[i],sizeof(uint64_t),1,in);
        all += sizes[i];
    }
     FreqTable ft;
    fread(ft.freq,sizeof(uint64_t),256,in);
    HuffNode* root = build_huffman_tree(&ft);
    BitReader* r = bit_reader_init(in);
    for(i=0;i<total;i++){
        char final_name[256];
        if(total == 1 && out_path != NULL){
            strncpy(final_name, out_path, sizeof(final_name)-1);
            final_name[sizeof(final_name)-1] = '\0';
        }
        else{
            sprintf(final_name, "output/%s",names[i]);
        }
        FILE* out = fopen(final_name,"wb");
        if(!out){fclose(in);free_huffman_tree(root);bit_reader_free(r);return -1;}
        HuffNode* cur = root;
        uint64_t j;
        for(j=0;j<sizes[i];j++){
            while(cur->left || cur->right){
                uint8_t b = bit_read(r);
                cur = b ? cur->right : cur->left;
            }
            fputc(cur->ch, out);
            cur = root;
        }
        fclose(out);
    }
    bit_reader_free(r);
    fclose(in);
    free_huffman_tree(root);
    return 0;
}

