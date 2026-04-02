#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "gc.h"

#define STACK_MAX_SIZE 256


VM* vm_create(void) {
    VM* vm = (VM*)malloc(sizeof(VM));
    vm->stackSize = 0;
    vm->stackCapacity = STACK_MAX_SIZE;
    vm->stack = (Object**)malloc(sizeof(Object*) * STACK_MAX_SIZE);
    vm->objects = NULL;
    vm->numObjects = 0;
    vm->maxObjects = 8;
    return vm;
}


void vm_destroy(VM* vm) {
    Object* object = vm->objects;
    while (object) {
        Object* next = object->next;
        free(object);
        object = next;
    }
    free(vm->stack);
    free(vm);
}


Object* vm_newObject(VM* vm, ObjectType type) {
    if (vm->numObjects == vm->maxObjects) {
        vm_gc(vm);
    }
    Object* object = (Object*)malloc(sizeof(Object));
    object->type = type;
    object->marked = 0;
    object->next = vm->objects;
    vm->objects = object;
    vm->numObjects++;
    return object;
}


void vm_push(VM* vm, Object* value) {
    if (vm->stackSize < vm->stackCapacity) {
        vm->stack[vm->stackSize++] = value;
    } else {
        fprintf(stderr, "Stack overflow!\n");
    }
}


Object* vm_pop(VM* vm) {
    if (vm->stackSize > 0) {
        return vm->stack[--vm->stackSize];
    }
    fprintf(stderr, "Stack underflow!\n");
    return NULL;
}


void vm_pushInt(VM* vm, int value) {
    Object* object = vm_newObject(vm, INT);
    object->value = value;
    vm_push(vm, object);
}


Object* vm_pushTwin(VM* vm) {
    Object* object = vm_newObject(vm, TWIN);
    object->tail = vm_pop(vm);
    object->head = vm_pop(vm);
    vm_push(vm, object);
    return object;
}


static void mark(Object* object) {
    if (object == NULL || object->marked) {
        return;
    }
    object->marked = 1;
    if (object->type == TWIN) {
        mark(object->head);
        mark(object->tail);
    }
}


static void markAll(VM* vm) {
    for (int i = 0; i < vm->stackSize; i++) {
        mark(vm->stack[i]);
    }
}


static void sweep(VM* vm) {
    Object** object = &vm->objects;
    while (*object) {
        if (!(*object)->marked) {
            Object* unreached = *object;
            *object = unreached->next;
            free(unreached);
            vm->numObjects--;
        } else {
            (*object)->marked = 0;
            object = &(*object)->next;
        }
    }
}

void vm_gc(VM* vm) {
    int before = vm->numObjects;
    markAll(vm);
    sweep(vm);
    printf("GC: Объектов до сборки: %d, удалено: %d, осталось: %d\n", 
           before, before - vm->numObjects, vm->numObjects);
}

void* gc_malloc(size_t size) {
    return malloc(size);
}

void gc_free(void* ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}

void gc_cleanup(void) {
    /* Удаление всех выделенных ресурсов */
}
