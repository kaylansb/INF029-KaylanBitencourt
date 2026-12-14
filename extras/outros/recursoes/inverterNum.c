#include <stdio.h>

int verificarNumeracaoDecimal(int num){
    int i = 1;
    while (num >= 10){
        num /= 10;
        i *= 10;
    }

    return i;
}

int inverterNum(int num){
    if (num == 0)
        return num;

    return inverterNum(num/10) + ((num % 10) * verificarNumeracaoDecimal(num));
}

// num: 0
// num: 2   inverter (0) + 2*1 = 2
// num: 25  inverter (2) = 2 + ((25%10=5) * 10 = 50) = 52
// num: 254 inverter(25) = 52 + ((254%10=4) * 100 = 400) = 452


int main(){
    int x;

    scanf("%d", &x);
    printf("resultado: %d\n", inverterNum(x));

    return 0;
}
