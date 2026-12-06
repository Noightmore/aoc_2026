#ifndef DICT_H
#define DICT_H

#include "vector_h.hpp"
#include <string.h>

#define DEFINE_DICT(Name, KeyType, ValueType, EQUAL)         \
typedef struct {                                            \
KeyType key;                                            \
ValueType value;                                        \
} Name##Entry;                                              \
\
typedef Vector(Name##Entry) Name;                           \
\
static inline Name##Entry *Name##_get(Name *dict,            \
KeyType key) {         \
for (size_t i = 0; i < dict->size; i++) {                \
if (EQUAL(dict->data[i].key, key))                   \
return &dict->data[i];                          \
}                                                       \
return NULL;                                            \
}

#define STR_EQUAL(a, b) (strcmp((a), (b)) == 0)
#define NUM_EQUAL(a, b) ((a) == (b))

#endif