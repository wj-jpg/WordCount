#include <stdio.h>
#include <string.h>
#include <ctype.h> // 用于 isalnum()

int countCharacters(FILE *file) {
    int count = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        count++;
    }
    return count;
}

int countWords(FILE *file) {
    int inWord = 0; // 0表示不在单词中，1表示在单词中
    int wordCount = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (isalnum(ch)) { // 当前字符是字母或数字
            if (!inWord) {
                inWord = 1;
                wordCount++;
            }
        } else if (ch == ' ' || ch == ',' || ch == '\n' || ch == '\t') {
            inWord = 0; // 遇到分隔符，离开单词状态
        }
        // 其他字符（如#）不做处理，维持当前 inWord 状态
    }
    return wordCount;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s [-c|-w] <filename>\n", argv[0]);
        return 1;
    }

    char *param = argv[1];
    char *filename = argv[2];

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    int result = 0;
    if (strcmp(param, "-c") == 0) {
        result = countCharacters(file);
        printf("字符数：%d\n", result);
    } else if (strcmp(param, "-w") == 0) {
        result = countWords(file);
        printf("单词数：%d\n", result);
    } else {
        printf("Error: Parameter must be -c or -w\n");
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}
