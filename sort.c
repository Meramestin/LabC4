#include "sort.h"

static int split(data_type *arr, int n, key_type pivot);
static key_type pick_pivot(data_type *arr, int n);
static void hoar(data_type *arr, int n);

static key_type pick_pivot(data_type *arr, int n) {
    return arr[n / 2].key;
}

static int split(data_type *arr, int n, key_type pivot) {
    int i = 0;
    int j = n - 1;

    while (i <= j) {
        while (i < n && arr[i].key < pivot) {
            i++;
        }

        while (j >= 0 && arr[j].key > pivot) {
            j--;
        }

        if (i <= j) {
            data_type temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    return i;
}

static void hoar(data_type *arr, int n) {
    key_type pivot;
    int i;

    if (n <= 1) {
        return;
    }

    pivot = pick_pivot(arr, n);
    i = split(arr, n, pivot);

    if (i <= 0) {
        hoar(arr + 1, n - 1);
        return;
    }

    if (i >= n) {
        hoar(arr, n - 1);
        return;
    }

    hoar(arr, i);
    hoar(arr + i, n - i);
}

void udt_hoar_sort(udt *d) {
    data_type arr[UDT_CAPACITY];
    size_t size;
    size_t i;

    if (d == NULL) {
        return;
    }

    size = udt_size(d);

    for (i = 0; i < size; i++) {
        arr[i] = udt_pop_front(d);
    }

    hoar(arr, (int)size);

    for (i = 0; i < size; i++) {
        udt_push_back(d, arr[i]);
    }
}
