#include "hasher.h"

char* hash(File f){

    EVP_MD_CTX* context = EVP_MD_CTX_new();
    EVP_Digest_Init_ex(context, EVP_sha256(), NULL);

    FILE* file = fopen(f.path, "rb");
    char buffer[4096];
    size_t bytes_read;

    while((bytes_read = fread(buffer, 1, 4096, file)) != 0){
        EVP_DigestUpdate(context, buffer, bytes_read);
    }

    unsigned char digest[32];
    unsigned int digest_length;
    EVP_DigestFinal_ex(context, digest, &digest_length);

    EVP_MD_CTX_free(context);
    fclose(file);

    char* result = malloc(65);
    if (result == NULL) {
        printf("Memory allocation error\n");
        return NULL;
    }
    for(int i = 0; i < 32; i++){
        sprintf(&result[2*i], "%02x", digest[i]);
    }

    return result;
}   