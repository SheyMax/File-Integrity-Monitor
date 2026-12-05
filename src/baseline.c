#include "baseline.h"

void create_baseline(File_list fl){

    FILE* f = fopen("baseline.txt", "w");

    fprintf(f, "%d\n", fl.length);
    for(int i = 0; i < fl.length; i++){
        char* file_hash = hash(fl.list[i]);
        fprintf(f, "%s %s\n", fl.list[i].path, file_hash);
        free(file_hash);
    }

    fclose(f);
}