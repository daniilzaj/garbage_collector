#include <stdio.h>
#include <stdlib.h>
#include "gc.h"

int main(int argc __attribute__((unused)), const char** argv __attribute__((unused))) {

    

    VM* vm = vm_create();
    


    vm_pushInt(vm, 1);
    vm_pushInt(vm, 2);
    vm_pushTwin(vm);  
    printf("В памяти: %d объектов\n\n", vm->numObjects);
    


    vm_pushInt(vm, 3);
    vm_pushInt(vm, 4);
    vm_pushTwin(vm);
    printf("В памяти: %d объектов\n\n", vm->numObjects);
    

    vm_pushInt(vm, 5);
    vm_pushInt(vm, 6);
    vm_pushTwin(vm);
    printf("В памяти: %d объектов\n", vm->numObjects);
    


    vm_pop(vm);
    printf("Объект удален из стека\n\n");
    


    vm_gc(vm);
    printf("После сборки в памяти: %d объектов\n\n", vm->numObjects);
    


    vm_pushInt(vm, 7);
    vm_pushInt(vm, 8);
    vm_pushTwin(vm);
    printf("В памяти: %d объектов\n\n", vm->numObjects);
    


    vm_destroy(vm);
    printf("Память освобождена успешно!\n");
    
    return 0;
}

