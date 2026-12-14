#include <stdio.h>

int exponencial(int k, int n){
    if (n == 0)
        return 1;

    if (n == 1)
        return k;

    return k * exponencial(k, n - 1);
}

// k = 2

// n = 1   return k
// n = 2   k * exp(1)
// n = 3   k * exp(2)

int main(){
    int k, n;

    scanf("%d %d", &k, &n);
    printf("result: %d\n", exponencial(k, n));

    return 0;
}
