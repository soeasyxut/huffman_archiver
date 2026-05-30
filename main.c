#include "archiver.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <windows.h>
long long get_microseconds() {
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (counter.QuadPart * 1000000LL) / freq.QuadPart;
}
long get_size(const char* path){
    struct stat s;
    if (stat(path, &s) == 0)
        return s.st_size;
    return -1;
}
void help(){
    printf("===== Huffman Multi-File Archiver =====\n");
    printf("Usage:\n");
    printf("  -c out.huf file1 [file2...]\n");
    printf("  -x in.huf [outfile]\n");
}
int main(int argc, char* argv[]){
    if (argc < 2)
    {
        help();
        return 1;
    }
    if (strcmp(argv[1], "-c") == 0){
        long total_ori = 0;
        for (int i = 3; i < argc; i++)
        {
            long sz = get_size(argv[i]);
            if (sz > 0)
                total_ori += sz;
        }
        long long start = get_microseconds();
        compress_multiple_files(argc - 3, argv + 3, argv[2]);
        long long end = get_microseconds();
        long comp = get_size(argv[2]);
        printf("Compression completed\n");
        printf("Total original size: %ld bytes\n", total_ori);
        printf("Compressed size: %ld bytes\n", comp);
        printf("Time elapsed: %.3f ms\n", (end - start) / 1000.0);
        if (total_ori <= 0){
            printf("Compression ratio: N/A (Empty file)\n");
        }
        else{
            double rate = 100.0 * comp / total_ori;
            printf("Compression ratio: %.2f%%", rate);
            if (rate > 100.00)
                printf("  [File expanded: Metadata overhead > Compression gain]");
            printf("\n");
        }
    }
    else if (strcmp(argv[1], "-x") == 0){
        if (argc < 3){
            help();
            return 1;
        }
        const char* in_path = argv[2];
        const char* out_path = (argc == 4) ? argv[3] : NULL;
        long long start = get_microseconds();
        decompress_multiple_files(in_path, out_path);
        long long end = get_microseconds();
        printf("Decompression completed\n");
        printf("Time elapsed: %.3f ms\n", (end - start) / 1000.0);
    }
    else{
        help();
        return 1;
    }
    printf("Press any key to continue...\n");
    system("pause > nul");
    return 0;
}

