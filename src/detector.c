#include "detector.h"

void detector_manual(File_list fl){

    FILE* f = fopen("detector.txt", "w");
    for(int i = 0; i < fl.length; i++){
        char* file_hash = hash(fl.list[i]);
        fprintf(f, "%s %s\n", fl.list[i].path, file_hash);
        free(file_hash);
    }
    fclose(f);

    FILE* b = fopen("baseline.txt", "r");
    FILE* d = fopen("detector.txt", "r");
    for(int i = 0; i < fl.length; i++){
        char baseline[1024];
        char detector[1024];
        fgets(baseline, 1024, b);
        fgets(detector, 1024, d);
        
        if(strcmp(baseline, detector)){
            printf("%s : MODIFICATION\n", fl.list[i].path);
        }
    }
    fclose(b);
    fclose(d);
}