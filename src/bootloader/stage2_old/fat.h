#pragma once
#include "stdint.h"

#define MAX_FILES_PER_DIR	64
#define NUM_FILES_TOTAL 	256
#define MAX_FOLDER_NAME_LEN	12 //This includes the trailing \0
#define MAX_FILE_NAME_LEN	256 //Including the traliing \0

typedef struct FAT_File {
        char name[MAX_FOLDER_NAME_LEN];
        struct FAT_File* children[MAX_FILES_PER_DIR];
        bool isDirectory;
        uint16_t startingCluster;
} FAT_File;

bool FAT_GenerateFATChildren(DISK* disk, FAT_File* parent, FAT_File* childrenBuffer, uint8_t* index, bool isRootDir);
void FAT_DisplayFileLayout(FAT_File* parent, uint8_t depth);
bool FAT_ReadFile(DISK* disk, const char* rawFilePath, void far* out);
bool FAT_FormatFileName(const char* rawFilePath, char far* out);
