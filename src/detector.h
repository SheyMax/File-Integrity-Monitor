#ifndef DETECTOR_H
#define DETECTOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/inotify.h>
#include "baseline.h"
#include "scanner.h"

void detector_manual(File_list fl);

#endif