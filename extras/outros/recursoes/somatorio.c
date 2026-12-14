#include <stdio.h>

int somatorio(int num){
    if (num == 1)
        return 1;

    return num + somatorio(num - 1);
}

// num: 1   return 1
// num: 2   num + soma(1)
// num: 3   num + soma(2)
// num: 4   num + soma(3)


int main(){
    int x;

    scanf("%d", &x);
    printf("result: %d\n", somatorio(x));

    return 0;
}
