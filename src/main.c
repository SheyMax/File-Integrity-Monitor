#include "baseline.H"
#include "detector.h"
#include "hasher.h"
#include "scanner.h"

int main(){

    while(1){

        int nb;
        File_list fl;
        fl.list = malloc(256*sizeof(File));
        fl.capacity = 256;
        fl.length = 0;
        int frequency = 1;

        printf("FMI : \n");
        printf("1 - Select files/folders\n");
        printf("2 - Configure frequency\n");
        printf("3 - Launch\n");
        printf("4 - Exit\n");
        scanf("Enter choice : %d", &nb);

        switch(nb){
            case 1 : 
                int choosing = 1;
                while(choosing){
                    int choice;
                    printf("1 - Add directory\n");
                    printf("2 - Add file\n");
                    printf("3 - Exit");
                    scanf("Enter choise : %d", &choice);
                    if(choice == 1){
                        char* path;
                        scanf("Enter path : %s", path);
                        scan_dir(path, &fl);
                    } else if(choise == 2){
                        char* path;
                        scanf("Enter path : %s", path);
                        scan_add(path, &fl);
                    } else if(choise == 3){
                        choosing = 1;
                    } else{
                        printf("Incorrect input");
                    }
                }
            case 2 :
                scanf("Enter a frequency (in s) : %d", &frequency);
            case 3 :
                if(fl.length == 0){
                    printf("Cannot launch : no file added");
                } else{
                    baseline_create(fl);
                    int choice = 1;
                    while(choice){
                        
                    }
                }
            case 4 :
                return;
        }
    }


    return 0;
}