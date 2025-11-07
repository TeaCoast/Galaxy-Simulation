#include <stdio.h>
#include <stdlib.h>

typedef struct FunctionQueue FunctionQueue;
struct FunctionQueue {
    void (*function)();
    FunctionQueue* pbefore;
};

FunctionQueue* pushMember(FunctionQueue* currentMember, void (*newFunction)()) {
    FunctionQueue* nextMember = malloc(sizeof(FunctionQueue));
    nextMember->function = newFunction;
    nextMember->pbefore = currentMember;
    return nextMember;
}

FunctionQueue* popMember(FunctionQueue* currentMember) {
    currentMember->function();
    FunctionQueue* lastMember = currentMember->pbefore;
    free(currentMember);
    return lastMember;
}


void submitQueue(FunctionQueue* currentMember) {
    FunctionQueue* lastMember;
    while (currentMember != NULL) {
        currentMember->function();
        lastMember = currentMember->pbefore;
        free(currentMember);
        currentMember = lastMember;
    }
}

void func1() {
    printf("func1 has executed\n");
}

void func2() {
    printf("func2 has executed\n");
}

void func3() {
    printf("func3 has executed\n");
}


int main() {
    FunctionQueue* queue;
    queue = pushMember(queue, *func1);
    queue = pushMember(queue, *func2);
    queue = pushMember(queue, *func3);

    submitQueue(queue);

    return 0;
}