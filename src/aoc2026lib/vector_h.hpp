#ifndef VECTOR_H
#define VECTOR_H

#include <alloca.h>
#include <stddef.h>
#include <string.h>

#define Vector(type) struct {                                \
type *data;                                              \
size_t size;                                             \
size_t capacity;                                         \
}

#define push_back(vec, value) do {                           \
__auto_type v_ = (vec);                                  \
\
if (v_->size == v_->capacity) {                          \
size_t cap_ = v_->capacity ? v_->capacity * 2 : 8;   \
void *tmp_ = alloca(cap_ * sizeof(*v_->data));        \
\
if (v_->size > 0)                                    \
memcpy(tmp_, v_->data,                           \
v_->size * sizeof(*v_->data));            \
\
v_->data = tmp_;                                     \
v_->capacity = cap_;                                 \
}                                                        \
\
v_->data[v_->size++] = (value);                           \
} while (0)

#endif