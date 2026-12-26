#include "baseline.h"
#include "detector.h"
#include "hasher.h"
#include "scanner.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Reads an integer, returns 1 if valid, 0 otherwise
static int read_int(int* value){

    int result = scanf("%d", value);
    if(result == EOF){ // CTRL + D : no more input to read
        printf("\n");
        exit(0);
    }
    if(result != 1){
        // Discard the invalid line, otherwise scanf would read it again forever
        int c;
        while((c = getchar()) != '\n' && c != EOF);
        return 0;
    }
    return 1;
}

int main(){

    File_list fl;
    fl.list = malloc(256*sizeof(File));
    if (fl.list == NULL) {
        printf("Memory allocation error\n");
        return 1;
    }
    fl.capacity = 256;
    fl.length = 0;
    int frequency = 1;

    while(1){

        int nb;

        printf("FMI : \n");
        printf("1 - Select files/folders\n");
        printf("2 - Configure frequency\n");
        printf("3 - Launch\n");
        printf("4 - Exit\n");
        printf("Enter choice : ");
        if(!read_int(&nb)){
            printf("Incorrect input\n");
            continue;
        }

        switch(nb){
            case 1 : {
                int choosing = 1;
                while(choosing){
                    int choice;
                    printf("1 - Add directory\n");
                    printf("2 - Add file\n");
                    printf("3 - Exit\n");
                    printf("Enter choice : ");
                    if(!read_int(&choice)){
                        printf("Incorrect input\n");
                        continue;
                    }
                    if(choice == 1){
                        char path[512];
                        printf("Enter path : ");
                        scanf("%511s", path);
                        scan_dir(path, &fl);
                    } else if(choice == 2){
                        char path[512];
                        printf("Enter path : ");
                        scanf("%511s", path);  
                        scan_add(path, &fl);
                    } else if(choice == 3){
                        choosing = 0;
                    } else{
                        printf("Incorrect input\n");
                    }
                }
                break;}
            case 2 :{
                int freq_tmp;
                printf("Enter a frequency (in s) : ");
                if(!read_int(&freq_tmp) || freq_tmp <= 0){
                    printf("Invalid frequency\n");
                } else{
                    frequency = freq_tmp;
                }
                break;}
            case 3 :
                if(fl.length == 0){
                    printf("Cannot launch : no file added\n");
                } else{
                    baseline_create(fl);
                    printf("CTRL + C to stop monitor\n");
                    while(1){
                        detector_manual(fl);
                        sleep(frequency);
                    }
                }
                break;
            case 4 :
                for (int i = 0; i < fl.length; i++) {
                    free(fl.list[i].path);
                }
                free(fl.list);
                return 0;
            default :
                printf("Incorrect input\n");
        }
    }

    free(fl.list);
    return 0;
}