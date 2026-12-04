#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h> // dir explorer
#include <sys/stat.h> // get data from files
#include <unistd.h> // make system calls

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

#endif