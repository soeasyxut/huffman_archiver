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
long get_size(const char* path)
{
    struct stat s;
    if (stat(path, &s) == 0)
        return s.st_size;
    return -1;
}
void help()
{
    printf("===== Huffman Multi?File Archiver =====\n");
    printf("Usage:\n");
    printf("  -c out.huf file1 [file2...]\n");
    printf("  -x in.huf\n");
}
int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        help();
        return 1;
    }
    if (strcmp(argv[1], "-c") == 0)
    {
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
        printf("压缩完成\n");
        printf("原始总大小：%ld 字节\n", total_ori);
        printf("压缩后大小：%ld 字节\n", comp);
        printf("耗时：%.3f 毫秒\n", (end - start) / 1000.0);
        if (total_ori <= 0)
        {
            printf("压缩率：N/A (空文件)\n");
        }
        else
        {
            double rate = 100.0 * comp / total_ori;
            printf("压缩率：%.2f%%", rate);
            if (rate > 100.00)
                printf(" 【文件膨胀：元数据开销大于压缩收益】");
            printf("\n");
        }
    }
    else if (strcmp(argv[1], "-x") == 0)
    {
        long long start = get_microseconds();
        decompress_multiple_files(argv[2]);
        long long end = get_microseconds();
        printf("解压完成\n");
        printf("耗时：%.3f 毫秒\n", (end - start) / 1000.0);
    }
    else
    {
        help();
        return 1;
    }

    return 0;
}

