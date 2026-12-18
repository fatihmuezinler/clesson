#include<stdio.h>

#define SIZE 3

struct MicroCT{
    int artical[SIZE][SIZE]; // real:full:1 ---fake:empty:0
    int horizantal_scanning[SIZE]; // 0 degree
    int vertical_scanning[SIZE]; // 90 degree
    int reconstruction[SIZE][SIZE]; // 2B display
};

void call(struct MicroCT *ct){
    int num;
    printf("3x3 matrix(Full:1 | Empty:0):\n ");
    for(int i=0;i<SIZE;i++){
        for(int j=0;j<SIZE;j++){
            do{
              printf("ARTICAL[%d][%d]",i,j);
              scanf("%d",&num);

              if(num !=0  && num !=1){
                printf("Error! Please enter only 1 or 0.");
              }

            } while (num != 0 && num != 1);
            ct->artical[i][j]=num;
        }
    }
}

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

void weak_point(struct MicroCT *ct, int *min, int *max) {
    *min = ct->reconstruction[0][0];
    *max = ct->reconstruction[0][0];

    for(int i=0;i<SIZE;i++){
        for(int j=0;j<SIZE;j++){
            int deger = ct->reconstruction[i][j];
            if (deger < *min) *min = deger;
            if (deger > *max) *max = deger;
        }
    }

    printf("ANALYSIS = Min: %d  || Max: %d ",*min,*max);

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (ct->reconstruction[i][j] == *min) {
                printf(" -> [%d][%d] (Deger: %d)\n", i, j, *min);
            }
        }
    }
}


/*void found_min_max(int *ptr, int *min, int *max) {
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
}*/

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
    struct MicroCT device;
    struct MicroCT *p = &device; //store adress of device in p

    call(p);

    print(p->artical,"REAL ARTICAL: ");
    scanning(p);
    recons(p);
    print(p->reconstruction,"RECONSTRUCTIONS: ");

    int min_a,max_a;


    //found_min_max(&p->reconstruction[0][0], &min_a, &max_a);
    weak_point(p, &min_a, &max_a);
    
    return 0;
}