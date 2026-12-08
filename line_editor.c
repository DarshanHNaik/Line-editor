#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 200
#define MAX_LEN 256

char doc[MAX_LINES][MAX_LEN];
int lineCount = 0;

void trimNewline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

void displayDocument() {
    if (lineCount == 0) {
        printf("[Document is empty]\n");
        return;
    }
    printf("\n--- Document (%d lines) ---\n", lineCount);
    for (int i = 0; i < lineCount; i++) {
        printf("%3d | %s\n", i + 1, doc[i]);
    }
    printf("---------------------------\n");
}

void insertLine(int pos, const char *text) {
    if (lineCount >= MAX_LINES) {
        printf("Error: Document is full (max %d lines).\n", MAX_LINES);
        return;
    }
    if (pos < 1 || pos > lineCount + 1) {
        printf("Error: Invalid line number. Valid range: 1 to %d.\n", lineCount + 1);
        return;
    }
    for (int i = lineCount; i >= pos; i--) {
        strcpy(doc[i], doc[i - 1]);
    }
    strncpy(doc[pos - 1], text, MAX_LEN - 1);
    doc[pos - 1][MAX_LEN - 1] = '\0';
    lineCount++;
    printf("Inserted at line %d.\n", pos);
}

void deleteLine(int pos) {
    if (lineCount == 0) {
        printf("Error: Document is empty. Nothing to delete.\n");
        return;
    }
    if (pos < 1 || pos > lineCount) {
        printf("Error: Invalid line number. Valid range: 1 to %d.\n", lineCount);
        return;
    }
    for (int i = pos - 1; i < lineCount - 1; i++) {
        strcpy(doc[i], doc[i + 1]);
    }
    lineCount--;
    printf("Deleted line %d.\n", pos);
}

void saveToFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: Could not open '%s' for writing.\n", filename);
        return;
    }
    for (int i = 0; i < lineCount; i++) {
        fprintf(fp, "%s\n", doc[i]);
    }
    fclose(fp);
    printf("Saved %d lines to '%s'.\n", lineCount, filename);
}

void loadFromFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: File '%s' not found.\n", filename);
        return;
    }
    lineCount = 0;
    char buffer[MAX_LEN];
    while (lineCount < MAX_LINES && fgets(buffer, MAX_LEN, fp)) {
        trimNewline(buffer);
        strcpy(doc[lineCount++], buffer);
    }
    fclose(fp);
    printf("Loaded %d lines from '%s'.\n", lineCount, filename);
}

void searchText(const char *query) {
    if (strlen(query) == 0) {
        printf("Error: Search query cannot be empty.\n");
        return;
    }
    int found = 0;
    for (int i = 0; i < lineCount; i++) {
        if (strstr(doc[i], query) != NULL) {
            printf("Match on line %d: %s\n", i + 1, doc[i]);
            found++;
        }
    }
    if (!found) printf("No matches found for '%s'.\n", query);
}

void findAndReplace(const char *oldWord, const char *newWord) {
    if (strlen(oldWord) == 0) {
        printf("Error: Target word cannot be empty.\n");
        return;
    }
    int totalReplacements = 0;
    size_t oldLen = strlen(oldWord), newLen = strlen(newWord);
    for (int i = 0; i < lineCount; i++) {
        char result[MAX_LEN] = "";
        char *curr = doc[i], *match;
        int lineReplaced = 0;
        while ((match = strstr(curr, oldWord)) != NULL) {
            size_t prefixLen = match - curr;
            if (strlen(result) + prefixLen + newLen >= MAX_LEN - 1) break;
            strncat(result, curr, prefixLen);
            strcat(result, newWord);
            curr = match + oldLen;
            totalReplacements++;
            lineReplaced = 1;
        }
        if (lineReplaced) {
            strncat(result, curr, MAX_LEN - strlen(result) - 1);
            strcpy(doc[i], result);
        }
    }
    printf("Replaced %d occurrence(s) of '%s' with '%s'.\n", totalReplacements, oldWord, newWord);
}

void showStats() {
    int words = 0, chars = 0;
    for (int i = 0; i < lineCount; i++) {
        chars += strlen(doc[i]);
        int inWord = 0;
        for (int j = 0; doc[i][j] != '\0'; j++) {
            if (isspace((unsigned char)doc[i][j])) inWord = 0;
            else if (!inWord) { inWord = 1; words++; }
        }
    }
    printf("Stats -> Lines: %d | Words: %d | Characters: %d\n", lineCount, words, chars);
}

void printHelp() {
    printf("\nCommands: i <line> <text> | d <line> | p | s <file> | l <file> | f <word> | r <old> | <new> | c | h | q\n\n");
}

int main(int argc, char *argv[]) {
    char input[512];
    printf("=== Simple Terminal Line Editor in C ===\n");
    if (argc > 1) loadFromFile(argv[1]);
    printHelp();
    while (1) {
        printf("ed> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        trimNewline(input);
        if (strlen(input) == 0) continue;
        char cmd = input[0];
        if (cmd == 'q' && input[1] == '\0') break;
        else if (cmd == 'p' && input[1] == '\0') displayDocument();
        else if (cmd == 'c' && input[1] == '\0') showStats();
        else if (cmd == 'h' && input[1] == '\0') printHelp();
        else if (cmd == 'i' && input[1] == ' ') {
            int line; char text[MAX_LEN] = "";
            if (sscanf(input + 2, "%d %[^\n]", &line, text) >= 1) insertLine(line, text);
            else printf("Usage: i <line> <text>\n");
        } else if (cmd == 'd' && input[1] == ' ') {
            int line;
            if (sscanf(input + 2, "%d", &line) == 1) deleteLine(line);
            else printf("Usage: d <line>\n");
        } else if (cmd == 's' && input[1] == ' ') saveToFile(input + 2);
        else if (cmd == 'l' && input[1] == ' ') loadFromFile(input + 2);
        else if (cmd == 'f' && input[1] == ' ') searchText(input + 2);
        else if (cmd == 'r' && input[1] == ' ') {
            char *sep = strstr(input + 2, " | ");
            if (sep) { *sep = '\0'; findAndReplace(input + 2, sep + 3); }
            else printf("Usage: r <old> | <new>\n");
        } else printf("Unknown command. Type 'h' for help.\n");
    }
    return 0;
}
