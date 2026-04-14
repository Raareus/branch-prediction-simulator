/*Written by Graham; for computer architecture*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc,char** argv){
    float miss;
    int GPB, RB, PAC, i, GHB, total, MaskGHBN, MaskAdd, GHBR, correct, wrong;
    char* file;
    float miss_prediction; 
    double MaskGHBT;
    char TN;
    long long unsigned  address, address_index;

    GPB = atoi(argv[1]); // M, the number of PC bits
    RB = atoi(argv[2]); // N, the number of bits for the history buffer
    file = argv[3];

    PAC = 1;
    for(i=0; i<GPB; i++){
        PAC = PAC * 2;
    }
    long long int PA[PAC];
    for(i=0; i<PAC; i++){ //PAC is the amount of entries in the Prediction table
        PA[i] = 2;
        //printf("Array values %lld\n", PA[i]);
    }
    correct = 0;
    wrong = 0;
    GHB = 0;
    GHBR = 0;
    MaskAdd = 1;
    for(i=1; i<GPB; i++){
        MaskAdd = MaskAdd << 1;
        MaskAdd++;
        //printf("Mask for address %d\n", MaskAdd);
    } 
    MaskGHBT = pow(2,(float)RB - 1);
    MaskGHBN = 0;
    for(i=1; i<RB; i++){
        MaskGHBN = MaskGHBN << 1;
        //printf("MaskGHBN: %d\n", MaskGHBN);
    }
    //printf("pass MaskGHBN\n");
    FILE *ptr; //file pointer
    ptr = fopen(file , "r"); //open file for reading
    if(ptr == NULL){
        printf("File open Failure!");
    }
    while(fscanf(ptr, "%llx %c\n", &address, &TN) != EOF){
        address_index = address/4;
        address_index = address_index % PAC;
        GHBR = GHB;
        for(i=0; i<(GPB-RB); i++){
             GHBR = GHBR * 2;
        }
        address_index = address_index ^ GHBR;
        switch(TN){
            case 't':
                switch(PA[address_index]){
                    case 3:
                        total++;
                        correct++;
                        GHB = GHB / 2;
                        GHB = GHB + MaskGHBT;
                        break;
                    case 2:
                        total++;
                        correct++;
                        PA[address_index]++;
                        GHB = GHB / 2;
                        GHB = GHB + MaskGHBT;
                        break;
                    case 1:
                        total++;
                        wrong++;
                        PA[address_index]++;
                        GHB = GHB / 2;
                        GHB = GHB + MaskGHBT;
                        break;
                    case 0:
                        total++;
                        wrong++;
                        PA[address_index]++;
                        GHB = GHB / 2;
                        GHB = GHB + MaskGHBT;
                        break;
                }
                break;
            /*
            case 'T':
                switch(PA[address_index]){
                    case 3:
                        total++;
                        correct++;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBT;
                        //printf("GHB T3: %d\n", GHB);
                        break;
                    case 2:
                        total++;
                        correct++;
                        PA[address_index]++;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBT;
                        //printf("GHB T2: %d\n", GHB);
                        break;
                    case 1:
                        total++;
                        wrong++;
                        PA[address_index]++;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBT;
                        //printf("GHB T1: %d\n", GHB);
                        break;
                    case 0:
                        total++;
                        wrong++;
                        PA[address_index]++;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBT;
                        //printf("GHB T0: %d\n", GHB);
                        break;
                }
                break;
                */
            case 'n':
                switch(PA[address_index]){
                    case 3:
                        total++;
                        wrong++;
                        PA[address_index]--;
                        GHB = GHB / 2;
                        break;
                    case 2:
                        total++;
                        wrong++;
                        PA[address_index]--;
                        GHB = GHB / 2;
                        break;
                    case 1:
                        total++;
                        correct++;
                        PA[address_index]--;
                        GHB = GHB / 2;
                        break;
                    case 0:
                        total++;
                        correct++;
                        GHB = GHB / 2;
                        //GHB = GHB | MaskGHBN;
                        //printf("TN inside n0 %c\n", TN);
                        break;
                }
                break;
            /*    
            case 'N':
                switch(PA[address_index]){
                    case 3:
                        total++;
                        wrong++;
                        PA[address_index]--;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBN;
                        break;
                    case 2:
                        total++;
                        wrong++;
                        PA[address_index]--;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBN;
                        break;
                    case 1:
                        total++;
                        correct++;
                        PA[address_index]--;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBN;
                        break;
                    case 0:
                        total++;
                        correct++;
                        GHB = GHB >> 1;
                        GHB = GHB | MaskGHBN;
                        break;
                }
                break;
                */
        }


    }
    //printf("correct: %d, wrong: %d\n", correct, wrong);
    miss_prediction = ((float)total - (float)correct) / (float)total;
    //printf("M: %d N: %d Miss_Predicton: %f\n", GPB, RB, miss_prediction);
    printf("%d %d %f\n", GPB, RB, miss_prediction);
    /*
    free(PA);
    PA = NULL; 
    if(PA == NULL){
        printf("Freeing Memory succesfull\n");
        return(0);
    }
    */
}