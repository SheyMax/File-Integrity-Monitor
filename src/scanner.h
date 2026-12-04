#ifndef SCANNER_H
#define SCANNER_H

struct file{

    char* path;
};
typedef struct file File;

struct file_list{

    File* list;
    int length;
};
typedef struct file_list File_list;

File_list scan(char* path);

#endif