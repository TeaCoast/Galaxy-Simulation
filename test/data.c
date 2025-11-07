#include <stdio.h>
#include <stdlib.h>

typedef struct Hello Hello;
struct Hello {
    int a;
    float b[3];
    double c;
};

Hello hi[] = {
    {1, {1.5f, 1.23f, 234.3f}, 5.5},
    {2, {1.5f, 1.23f, 234.3f}, 9.1234},
    {100, {1.5f, 1.23f, 234.3f}, 10.3142}
};

int main() {
    printf("%f\n", *(float*)((void*)hi + sizeof(int) * 2 + 3* sizeof(float) + sizeof(double)));

    printf("%f\n", (float) 2 / 3);

    return 0;
}