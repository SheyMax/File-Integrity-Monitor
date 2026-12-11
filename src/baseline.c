#include "baseline.h"

void baseline_create(File_list fl){

    FILE* f = fopen("baseline.txt", "w");

    for(int i = 0; i < fl.length; i++){
        char* file_hash = hash(fl.list[i]);
        fprintf(f, "%s %s\n", fl.list[i].path, file_hash);
        free(file_hash);
    }

    fclose(f);
}