#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MACROS 100
#define MAX_LINE 1024

int main() {
    FILE *f = fopen("1laba.c", "r"); // открываем файл с кодом
    if (!f) {
        perror("Не удалось открыть файл");
        return 1;
    }

    char *macros[MAX_MACROS]; // список макроимен
    int macros_count = 0;

    char line[MAX_LINE]; 

    // сначала счение всегоо файла потом сборка макроимен 
    while (fgets(line, MAX_LINE, f)) {
        if (strncmp(line, "#define", 7) == 0) {
            char name[100];
            if (sscanf(line, "#define %99s", name) == 1) {
                macros[macros_count] = strdup(name); // сохранение имени
                macros_count++;
            }
        }
    }

    rewind(f); // возвращение в начло файла

    // вывод всего этого добра с подсветкой, как полагается 
    while (fgets(line, MAX_LINE, f)) {
        for (int i = 0; i < macros_count; i++) {
            char *pos = strstr(line, macros[i]);
            if (pos) {
                // вывод ьекста до макроимени
                *pos = '\0';
                printf("%s", line);

                // выводж красного макроимени
                printf("\033[33m%s\033[0m", macros[i]);
                // и остаток строки 
                printf("%s", pos + strlen(macros[i]));
                goto next_line; // ну понятно я думаю
            }
        }

        // если нет макроимен то просто печает сторку
        printf("%s", line);
        next_line:;
    }
    fclose(f);
    return 0;
}
    