#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME_LEN 256

/* 统计字符数 */
long count_chars(const char *filename) {
    FILE *fp;
    long count = 0;
    int ch;
    
    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "错误：无法打开文件 '%s'\n", filename);
        return -1;
    }
    
    /* 逐个字符读取并计数 */
    while ((ch = fgetc(fp)) != EOF) {
        count++;
    }
    
    fclose(fp);
    return count;
}

/* 统计单词数 */
long count_words(const char *filename) {
    FILE *fp;
    long count = 0;
    int ch;
    int in_word = 0;  /* 是否正在单词中 */
    
    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "错误：无法打开文件 '%s'\n", filename);
        return -1;
    }
    
    /* 逐个字符读取，识别单词边界 */
    while ((ch = fgetc(fp)) != EOF) {
        /* 单词分隔符：空格、逗号、制表符、换行符 */
        if (ch == ' ' || ch == ',' || ch == '\t' || ch == '\n') {
            /* 如果之前正在单词中，则结束一个单词 */
            if (in_word) {
                in_word = 0;
                count++;
            }
        } else {
            /* 非分隔符，表示在单词中 */
            in_word = 1;
        }
    }
    
    /* 处理文件末尾可能存在的最后一个单词 */
    if (in_word) {
        count++;
    }
    
    fclose(fp);
    return count;
}

/* 显示帮助信息 */
void show_usage(const char *program_name) {
    fprintf(stderr, "用法: %s [参数] [文件名]\n", program_name);
    fprintf(stderr, "参数:\n");
    fprintf(stderr, "  -c    统计字符数\n");
    fprintf(stderr, "  -w    统计单词数\n");
    fprintf(stderr, "示例:\n");
    fprintf(stderr, "  %s -c input.txt    # 统计input.txt中的字符数\n", program_name);
    fprintf(stderr, "  %s -w input.txt    # 统计input.txt中的单词数\n", program_name);
}

int main(int argc, char *argv[]) {
    char *parameter = NULL;
    char *filename = NULL;
    long result;
    
    /* 检查命令行参数个数 */
    if (argc != 3) {
        fprintf(stderr, "错误：参数数量不正确\n");
        show_usage(argv[0]);
        return 1;
    }
    
    parameter = argv[1];
    filename = argv[2];
    
    /* 验证参数是否为 -c 或 -w */
    if (strcmp(parameter, "-c") != 0 && strcmp(parameter, "-w") != 0) {
        fprintf(stderr, "错误：无效的参数 '%s'\n", parameter);
        show_usage(argv[0]);
        return 1;
    }
    
    /* 根据参数执行相应的统计 */
    if (strcmp(parameter, "-c") == 0) {
        result = count_chars(filename);
        if (result >= 0) {
            printf("%ld\n", result);
        } else {
            return 1;
        }
    } else if (strcmp(parameter, "-w") == 0) {
        result = count_words(filename);
        if (result >= 0) {
            printf("%ld\n", result);
        } else {
            return 1;
        }
    }
    
    return 0;
}