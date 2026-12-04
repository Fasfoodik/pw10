/* ENCODING: KOI8-R */
#include <stdio.h>
#include "stringfunc.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Используйте: ./main <маршрут> [параметр] < input > output\n");
        return 2;
    }

    if (sravnenie(argv[1], "1") == 0) {
        if (argc != 2) {
            printf("маршрут 1 не требует параметр\n");
            return 2;
        }
        task_1();
    } else if (sravnenie(argv[1], "2/1") == 0) {
        if (argc != 2) {
            printf("маршрут 2/1 не требует параметр\n");
            return 2;
        }
        task_21();
    } else if (sravnenie(argv[1], "3/4") == 0) {
        if (argc != 2) {
            printf("маршрут 3/4 не требует параметр\n");
            return 2;
        }
        task_34();
    } else if (sravnenie(argv[1], "4/7") == 0) {
        if (argc != 3) {
            printf("Используйте: ./main 4/7 <смещение> < input > output\n");
            return 2;
        }
        return task_47(argv[2]);
    } else {
        printf(" маршрут не входит в вариант\n");
        return 4;
    }

    return 0;
}
