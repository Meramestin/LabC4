#ifndef _UDT_H_
#define _UDT_H_

#include <stdbool.h>
#include <stddef.h>

typedef double key_type;
typedef double value_type;

typedef struct {
    key_type key;
    value_type value;
} data_type;

#define UDT_CAPACITY 100

typedef struct {
    data_type data[UDT_CAPACITY];
    size_t size;
} udt;

void udt_create(udt *d);
bool udt_is_empty(const udt *d);
bool udt_is_full(const udt *d);
void udt_push_front(udt *d, data_type value);
void udt_push_back(udt *d, data_type value);
data_type udt_pop_front(udt *d);
data_type udt_pop_back(udt *d);
void udt_print(const udt *d);
size_t udt_size(const udt *d);
void udt_insert(udt *d, const data_type value);
void udt_erase(udt *d, const key_type key);
void udt_concat(udt *first, udt *second);

#endif
