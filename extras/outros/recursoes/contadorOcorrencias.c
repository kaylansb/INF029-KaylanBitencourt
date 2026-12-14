#include <stdio.h>

int contarOcorrencias(int num, int k){
    if (num == 0)
        return 0;

    if (num % 10 == k)
        return 1 + contarOcorrencias(num / 10, k);
    else
        return contarOcorrencias(num / 10, k);
}

// num: 7 2 9 2  k: 2


// num: 0
// num: 7         contar(0)
// num: 7 2       return 1 + contar(7)
// num: 7 2 9     contar(72)
// num: 7 2 9 2   return 1 + contar(729)


int main(){
    int num, k;

    scanf("%d %d", &num, &k);
    printf("ocorrências: %d\n", contarOcorrencias(num, k));

    return 0;
}
