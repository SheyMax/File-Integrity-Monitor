#ifndef HASHER_H
#define HASHER_H

#include <openssl/evp.h>
#include <stdio.h>
#include "scanner.h"

char* hash(File f);

#endif