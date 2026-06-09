#include "udt.h"

#include <stdio.h>

void udt_create(udt *d) {
    if (d == NULL) {
        return;
    }

    d->size = 0;
}

bool udt_is_empty(const udt *d) {
    return d == NULL || d->size == 0;
}

bool udt_is_full(const udt *d) {
    return d != NULL && d->size >= UDT_CAPACITY;
}

void udt_push_front(udt *d, data_type value) {
    size_t i;

    if (d == NULL) {
        return;
    }

    if (udt_is_full(d)) {
        printf("Ошибка: дек переполнен.\n");
        return;
    }

    for (i = d->size; i > 0; i--) {
        d->data[i] = d->data[i - 1];
    }

    d->data[0] = value;
    d->size++;
}

void udt_push_back(udt *d, data_type value) {
    if (d == NULL) {
        return;
    }

    if (udt_is_full(d)) {
        printf("Ошибка: дек переполнен.\n");
        return;
    }

    d->data[d->size] = value;
    d->size++;
}

data_type udt_pop_front(udt *d) {
    data_type empty = {0.0, 0.0};
    size_t i;

    if (d == NULL || udt_is_empty(d)) {
        printf("Ошибка: попытка извлечь элемент из пустого дека.\n");
        return empty;
    }

    empty = d->data[0];

    for (i = 1; i < d->size; i++) {
        d->data[i - 1] = d->data[i];
    }

    d->size--;
    return empty;
}

data_type udt_pop_back(udt *d) {
    data_type empty = {0.0, 0.0};

    if (d == NULL || udt_is_empty(d)) {
        printf("Ошибка: попытка извлечь элемент из пустого дека.\n");
        return empty;
    }

    d->size--;
    return d->data[d->size];
}

void udt_print(const udt *d) {
    size_t i;

    if (d == NULL || udt_is_empty(d)) {
        printf("Дек пуст.\n");
        return;
    }

    for (i = 0; i < d->size; i++) {
        printf("[%zu] key = %.2f value = %.2f\n", i, d->data[i].key, d->data[i].value);
    }
}

size_t udt_size(const udt *d) {
    if (d == NULL) {
        return 0;
    }

    return d->size;
}

void udt_insert(udt *d, const data_type value) {
    udt_push_back(d, value);
}

void udt_erase(udt *d, const key_type key) {
    size_t i;
    size_t j;

    if (d == NULL || udt_is_empty(d)) {
        printf("Ошибка: дек пуст, удалить элемент нельзя.\n");
        return;
    }

    for (i = 0; i < d->size; i++) {
        if (d->data[i].key == key) {
            for (j = i + 1; j < d->size; j++) {
                d->data[j - 1] = d->data[j];
            }

            d->size--;
            return;
        }
    }

    printf("Ошибка: элемент с таким ключом не найден.\n");
}

void udt_concat(udt *first, udt *second) {
    data_type value;

    if (first == NULL || second == NULL) {
        return;
    }

    while (!udt_is_empty(second)) {
        if (udt_is_full(first)) {
            printf("Ошибка: первый дек переполнен, конкатенация остановлена.\n");
            return;
        }

        value = udt_pop_front(second);
        udt_push_back(first, value);
    }
}
