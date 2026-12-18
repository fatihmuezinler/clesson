#include<stdio.h>

#define SIZE 3

struct MicroCT{
    int artical[SIZE][SIZE]; // real:full:1 ---fake:empty:0
    int horizantal_scanning[SIZE]; // 0 degree
    int vertical_scanning[SIZE]; // 90 degree
    int reconstruction[SIZE][SIZE]; // 2B display
};

void scanning(struct MicroCT *ct){
    for(int i=0;i<SIZE;i++){
        ct->horizantal_scanning[i]=0;//delete trash num
        ct->vertical_scanning[i]=0;//delete trash num
        for(int j=0;j<SIZE;j++){
            ct->horizantal_scanning[i] += ct->artical[i][j]; //horizantal total(0 degree)
            ct->vertical_scanning[i] += ct->artical[j][i]; //vertical total (90 degree)
        }
    }
}

void recons(struct MicroCT *ct){
    for(int i=0;i<SIZE;i++){
        for(int j=0;j<SIZE;j++){
            ct->reconstruction[i][j] = ct->horizantal_scanning[i] + ct->vertical_scanning[j]; //stacks one on the top of together 
        }
    }
}

void found_min_max(int *ptr, int *min, int *max) {
    *min=*ptr;
    *max=*ptr;

    for(int i=0;i<SIZE*SIZE;i++){
        if(*(ptr+i)<*min){
            *min=*(ptr+i);
        }
        if(*(ptr+i)>*max){
            *max=*(ptr+i);
        }
    }
}

void print(int matrix[SIZE][SIZE],const char *tittle){ //print line
    printf("%s\n", tittle);
    for(int i=0;i<SIZE;i++){
         for(int j=0;j<SIZE;j++){
            printf("%d",matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int min_a;
    int max_a;
    struct MicroCT device = {
        .artical = {
            {1, 1, 1},
            {1, 0, 1},
            {1, 1, 1}
        }
    };
    struct MicroCT *p = &device; //store adress of device in p

    print(p->artical,"REAL ARTICAL: ");
    scanning(p);
    recons(p);
    print(p->reconstruction,"RECONSTRUCTIONS: ");
    found_min_max(&p->reconstruction[0][0], &min_a, &max_a);

    printf("\nAnalysis -> Min : %d | Max : %d\n", min_a, max_a);

    
    return 0;
}












printf("\nAnaliz -> Min Yogunluk: %d | Max Yogunluk: %d\n", *min, *max);
    printf("Zayif Nokta / Bosluk Konumu (Satir, Sutun):\n");

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (ct->reconstruction[i][j] == *min) {
                printf(" -> [%d][%d] (Deger: %d)\n", i, j, *min);
            }
        }
    }