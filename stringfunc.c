#include <stdio.h>
#include "stringfunc.h"

/* Проверка символа на букву в кодировке KOI8-R */
static int letter(char ch) {
    const char *vse = "абвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (int i = 0; vse[i] != '\0'; i++) {
        if (ch == vse[i]) {
            return 1;
        }
    }
    return 0;
}

/* Проверка символа на цифру */
static int digit(char ch) {
    return (ch >= '0' && ch <= '9');
}

/* Проверка символа на пробельный разделитель */
static int space(char ch) {
    return (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r');
}

/* Сдвиг одной буквы в заданном алфавите на sdvig позиций */
static char sdvig_bukvy(char ch, const char *alf, int len, int sdvig) {
    for (int i = 0; i < len; i++) {
        if (ch == alf[i]) {
            int pos = (i + (sdvig % len) + len) % len;
            return alf[pos];
        }
    }
    return '\0';
}

/* Побайтовое сравнение двух строк */
int sravnenie(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] == s2[i] && s1[i] != '\0') {
        i++;
    }
    return (unsigned char)s1[i] - (unsigned char)s2[i];
}

/* Задача 1: посчитать, сколько раз каждый символ встречается во входном тексте */
void task_1(void) {
    int chet[256] = {0};
    int ch;

    while ((ch = getchar()) != EOF) {
        chet[(unsigned char)ch]++;
    }

    /* Вывод по возрастанию числового кода символа */
    for (int i = 0; i < 256; i++) {
        if (chet[i] > 0) {
            if (i == '\n') {
                printf("\\n\t%d\n", chet[i]);
            } else if (i == '\t') {
                printf("\\t\t%d\n", chet[i]);
            } else if (i == '\r') {
                printf("\\r\t%d\n", chet[i]);
            } else {
                printf("%c\t%d\n", i, chet[i]);
            }
        }
    }
}

/* Задача 2/1: определить среднюю длину базового слова в тексте */
void task_21(void) {
    int ch;
    int bukv = 0;
    int slov = 0;
    int bilo = 0;

    while ((ch = getchar()) != EOF) {
        if (letter((char)ch) || digit((char)ch)) {
            bukv++;
            bilo = 1;
        } else {
            if (bilo) {
                slov++;
                bilo = 0;
            }
        }
    }

    if (bilo) {
        slov++;
    }

    if (slov == 0) {
        printf("0.000\n");
    } else {
        printf("%.3f\n", (double)bukv / slov);
    }
}

/* Задача 3/4: подсчитать количество знаков препинания в тексте */
void task_34(void) {
    int ch;
    int znaki = 0;

    while ((ch = getchar()) != EOF) {
        if (!letter((char)ch) && !digit((char)ch) && !space((char)ch)) {
            znaki++;
        }
    }

    printf("%d\n", znaki);
}

/* Задача 4/7: шифр Цезаря (русский алфавит - 33 буквы, латинский - 26 букв) */
int task_47(const char *str) {
    int i = 0;
    int znak = 1;
    int sdvig = 0;

    if (str[0] == '-') {
        znak = -1;
        i = 1;
    } else if (str[0] == '+') {
        i = 1;
    }

    if (str[i] == '\0') {
        fprintf(stderr, "параметр должен быть целым числом\n");
        return 3;
    }

    while (str[i] != '\0') {
        if (!digit(str[i])) {
            fprintf(stderr, "Ошибка: параметр должен быть целым числом\n");
            return 3;
        }
        sdvig = (sdvig * 10 + (str[i] - '0')) % 858;
        i++;
    }
    sdvig = sdvig * znak;

    const char *rus_mal = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    const char *rus_bol = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    const char *lat_mal = "abcdefghijklmnopqrstuvwxyz";
    const char *lat_bol = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    int ch;
    while ((ch = getchar()) != EOF) {
        char res = sdvig_bukvy((char)ch, rus_mal, 33, sdvig);
        if (res == '\0') res = sdvig_bukvy((char)ch, rus_bol, 33, sdvig);
        if (res == '\0') res = sdvig_bukvy((char)ch, lat_mal, 26, sdvig);
        if (res == '\0') res = sdvig_bukvy((char)ch, lat_bol, 26, sdvig);

        if (res != '\0') {
            putchar(res);
        } else {
            putchar(ch);
        }
    }

    return 0;
}
