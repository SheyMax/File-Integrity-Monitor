#include "scanner.h"

void scan_dir(char* repository, File_list* fl){

    DIR* directory = opendir(repository);
    if (directory == NULL) {
        perror("Error opening directory");
        return;
    }

    struct dirent* entry;
    while((entry = readdir(directory)) != NULL){

        if(entry->d_type == DT_REG){
            char* file_path = malloc(strlen(repository) + strlen(entry->d_name) + 2);
            if (file_path == NULL) {
                printf("Memory allocation error\n");
                return;
            }
            strcpy(file_path, repository);
            strcat(file_path, "/");
            strcat(file_path, entry->d_name);
            scan_add(file_path, fl);
            free(file_path);

        } else if(entry->d_type == DT_DIR && (strcmp(entry->d_name, ".") && strcmp(entry->d_name, ".."))){
            char* updated_repository = malloc(strlen(repository) + strlen(entry->d_name) + 2);
            if (updated_repository == NULL) {
                printf("Memory allocation error\n");
                return;
            }
            strcpy(updated_repository, repository);
            strcat(updated_repository, "/");
            strcat(updated_repository, entry->d_name);
            scan_dir(updated_repository, fl);
            free(updated_repository);
        }
    }
    closedir(directory);
}

void scan_add(char* file_path, File_list* fl){

    File f;
    f.path = strdup(file_path);
    if (f.path == NULL) {
            printf("Memory allocation error\n");
            return;
        }

    if(fl->capacity == 0){
        fl->list = realloc(fl->list, (fl->length+256)*sizeof(File));
        if (fl->list == NULL) {
            printf("Memory allocation error\n");
            return;
        }
        fl->capacity = 256;
    }

    fl->list[fl->length] = f;
    fl->capacity--;
    fl->length++;
}