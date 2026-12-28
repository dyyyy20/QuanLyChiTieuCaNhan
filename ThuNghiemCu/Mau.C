#include <stdio.h>

int main(){
    int thoat = 0;
    while(1){
        printf("Ban hay chon cac chuc nang sau:\n");
        printf("3/Lich su giao dich.\n");
        scanf("%d", &thoat);
        if (thoat < 0 || thoat > 5){break;}
    }
    return 0;
}