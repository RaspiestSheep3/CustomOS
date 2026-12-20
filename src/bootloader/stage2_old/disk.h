#pragma once
#include "stdint.h"
#include "x86.h"

//Floppy specific; not needed for modern storage as those use LBA instead of CHS
#define SECTORS_PER_TRACK 	18
#define HEADS_PER_CYLINDER	2
#define SECTORS_PER_CLUSTER	1
#define BYTES_PER_SECTOR	512
#define FAT_FILE_ENTRY_SIZE	32
#define FAT_DATA_START_CLUSTER	33

typedef struct{
	uint8_t diskID;
	uint16_t cylinders;
	uint16_t sectors;
	uint16_t heads;
} DISK;

//bool DISK_Initialise(DISK* disk, uint8_t driveNumber);
bool DISK_ReadSectors(DISK* disk, uint32_t lba, uint8_t numSectors, void far* out);
bool DISK_OpenFile(DISK* disk, const char* fileName, void far* out);
bool DISK_OpenFATTable(DISK* disk, void far* out);
bool DISK_ReadSectorsWithFAT(DISK* disk, uint8_t* fatClusterTable, uint16_t startingCluster, void far* out);
