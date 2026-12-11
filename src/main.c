#include "baseline.h"
#include "detector.h"
#include "hasher.h"
#include "scanner.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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
        scanf("%d", &nb);

        switch(nb){
            case 1 : {
                int choosing = 1;
                while(choosing){
                    int choice;
                    printf("1 - Add directory\n");
                    printf("2 - Add file\n");
                    printf("3 - Exit\n");
                    printf("Enter choice : ");
                    scanf("%d", &choice);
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
                scanf("%d", &freq_tmp);
                if(freq_tmp <= 0){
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
        }
    }

    free(fl.list);
    return 0;
}