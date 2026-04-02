#ifndef GARBAGE_COLLECTOR_H
#define GARBAGE_COLLECTOR_H

#include <stddef.h>
#include <stdio.h>

/* Типы объектов */
typedef enum {
    INT,
    TWIN
} ObjectType;

/* Структура объекта */
typedef struct Object {
    ObjectType type;
    int marked;
    struct Object* next;
    union {
        int value;
        struct {
            struct Object* head;
            struct Object* tail;
        };
    };
} Object;

/* Виртуальная машина с встроенным сборщиком мусора */
typedef struct {
    Object** stack;
    int stackSize;
    int stackCapacity;
    Object* objects;
    int numObjects;
    int maxObjects;
} VM;

/* Функции GC */
VM* vm_create(void);
void vm_destroy(VM* vm);
Object* vm_newObject(VM* vm, ObjectType type);
void vm_push(VM* vm, Object* value);
Object* vm_pop(VM* vm);
void vm_pushInt(VM* vm, int value);
Object* vm_pushTwin(VM* vm);
void vm_gc(VM* vm);

/* Общие функции памяти */
void* gc_malloc(size_t size);
void gc_free(void* ptr);
void gc_cleanup(void);

#endif /* GARBAGE_COLLECTOR_H */
