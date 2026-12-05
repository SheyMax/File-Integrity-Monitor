#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h> // dir explorer

struct file{

    char* path;
};
typedef struct file File;

struct file_list{

    File* list;
    int length;
    int capacity;
};
typedef struct file_list File_list;

void scan_dir(char* repository, File_list* list);
void scan_add(char* file_path, File_list* fl);

#endif