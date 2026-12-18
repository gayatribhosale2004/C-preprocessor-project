#include <stdio.h>

#define PI 3.14
#define MAX 100
#define SQUARE(x) ((x)*(x))
#define ADD(a,b) ((a)+(b))

int main()
{
    int a = 5;

    printf("%f\n", PI);
    printf("%d\n", MAX);
    printf("%d\n", SQUARE(a));
    printf("%d\n", ADD(10,20));

    return 0;
}
