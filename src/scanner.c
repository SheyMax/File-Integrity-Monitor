#include "scanner.h"

void scan_dir(char* repository, File_list* fl){

    DIR* directory = opendir(repository);

    struct dirent* entry;
    while((entry = readdir(directory)) != NULL){

        if(entry->d_type == DT_REG){
            if(fl->capacity == 0){
                fl->list = realloc(fl->list, (fl->length+256)*sizeof(File));
                fl->capacity = 256;
            }
                char* file_path = malloc(strlen(repository) + strlen(entry->d_name) + 2);
                strcpy(file_path, repository);
                strcat(file_path, "/");
                strcat(file_path, entry->d_name);
                File f;
                f.path = file_path;
                fl->list[fl->length] = f;

                fl->capacity--;
                fl->length++;

        } else if(entry->d_type == DT_DIR && (strcmp(entry->d_name, ".") && strcmp(entry->d_name, ".."))){
            char* updated_repository = malloc(strlen(repository) + strlen(entry->d_name) + 2);
            strcpy(updated_repository, repository);
            strcat(updated_repository, "/");
            strcat(updated_repository, entry->d_name);
            scan_dir(updated_repository, fl);
            free(updated_repository);
        }
    }
    closedir(directory);
}