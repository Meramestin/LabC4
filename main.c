#include <stdio.h>
#include <stdlib.h>

#include "sort.h"
#include "udt.h"

static int read_int(const char *message, int *value);
static int read_double(const char *message, double *value);
static void print_menu(void);
static void add_element(udt *d, const char *name);
static void print_deques(const udt *first, const udt *second);

static int read_int(const char *message, int *value) {
    char line[128];
    int count;

    printf("%s", message);

    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Ошибка ввода.\n");
        return 0;
    }

    count = sscanf(line, "%d", value);
    if (count != 1) {
        printf("Ошибка: нужно ввести целое число.\n");
        return 0;
    }

    return 1;
}

static int read_double(const char *message, double *value) {
    char line[128];
    int count;

    printf("%s", message);

    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Ошибка ввода.\n");
        return 0;
    }

    count = sscanf(line, "%lf", value);
    if (count != 1) {
        printf("Ошибка: нужно ввести число.\n");
        return 0;
    }

    return 1;
}

static void print_menu(void) {
    printf("\nМеню:\n");
    printf("1. Добавить элемент в первый дек\n");
    printf("2. Добавить элемент во второй дек\n");
    printf("3. Печать деков\n");
    printf("4. Конкатенировать второй дек к первому\n");
    printf("5. Отсортировать первый дек методом Хоара\n");
    printf("6. Очистить деки\n");
    printf("0. Выход\n");
}

static void add_element(udt *d, const char *name) {
    data_type value;

    printf("Добавление элемента в %s дек.\n", name);

    if (!read_double("Введите key: ", &value.key)) {
        return;
    }

    if (!read_double("Введите value: ", &value.value)) {
        return;
    }

    udt_push_back(d, value);
}

static void print_deques(const udt *first, const udt *second) {
    printf("\nПервый дек:\n");
    udt_print(first);

    printf("\nВторой дек:\n");
    udt_print(second);
}

int main(void) {
    udt first;
    udt second;
    int command;
    int work = 1;

    udt_create(&first);
    udt_create(&second);

    while (work) {
        print_menu();

        if (!read_int("Выберите пункт: ", &command)) {
            continue;
        }

        switch (command) {
        case 1:
            add_element(&first, "первый");
            break;
        case 2:
            add_element(&second, "второй");
            break;
        case 3:
            print_deques(&first, &second);
            break;
        case 4:
            udt_concat(&first, &second);
            printf("Конкатенация выполнена.\n");
            break;
        case 5:
            udt_hoar_sort(&first);
            printf("Первый дек отсортирован.\n");
            break;
        case 6:
            udt_create(&first);
            udt_create(&second);
            printf("Деки очищены.\n");
            break;
        case 0:
            work = 0;
            break;
        default:
            printf("Ошибка: такого пункта меню нет.\n");
            break;
        }
    }

    return EXIT_SUCCESS;
}
