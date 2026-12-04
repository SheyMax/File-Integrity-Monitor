#include "scanner.h"
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h> // dir explorer
#include <sys/stat.h> // get data from files
#include <unistd.h> // make system calls

void scan_dir(char* repository, File_list* fl){

    DIR* directory = opendir(repository);

    struct dirent* entry;
    while((entry = readdir(directory)) != NULL){

        if(entry->d_type == DT_REG){

            if(fl->capacity == 0){
                fl->list = realloc(fl->list, 256*sizeof(File));
                fl->capacity = 256;
                // Ajouter le fichier dans le tableau list de fl
                fl->capacity--;
                fl->length++;
            } else{
                // Ajouter le fichier dans le tableau list de fl
                fl->capacity--;
                fl->length++;
            }
        } else if(entry->d_type == DT_DIR && (entry->d_name != "." || entry->d_name != "..")){
            scan_dir(entry->d_name, fl);
        }
    }


}