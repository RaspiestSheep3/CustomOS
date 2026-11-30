#include "fat.h"
#include "stdio.h"
#include "memdefs.h"
#include "utility.h"
#include "string.h"
#include "memory.h"

#define SECTOR_SIZE 		512
#define MAX_PATH_SIZE		256
#define MAX_FILE_HANDLES	10
#define ROOT_DIRECTORY_HANDLE	-1

#pragma pack(push, 1)
typedef struct {
    uint8_t BootJumpInstruction[3];
    uint8_t OemIdentifier[8];
    uint16_t BytesPerSector;
    uint8_t SectorsPerCluster;
    uint16_t ReservedSectors;
    uint8_t FatCount;
    uint16_t DirEntryCount;
    uint16_t TotalSectors;
    uint8_t MediaDescriptorType;
    uint16_t SectorsPerFat;
    uint16_t SectorsPerTrack;
    uint16_t Heads;
    uint32_t HiddenSectors;
    uint32_t LargeSectorCount;

    // extended boot record
    uint8_t DriveNumber;
    uint8_t _Reserved;
    uint8_t Signature;
    uint32_t VolumeId;          //Value doesn't matter
    uint8_t VolumeLabel[11];    // 11B excatly
    uint8_t SystemId[8];
} FAT_BootSector;
#pragma pack(pop)

typedef struct {
	FAT_File Public;
	bool opened;
	uint32_t firstCluster;
	uint32_t currentCluster;
	uint32_t currentSectorInCluster;
	uint8_t buffer[SECTOR_SIZE];
} FAT_FileData;

typedef struct {
	union {
		FAT_BootSector bootSector;
		uint8_t bootSectorBytes[SECTOR_SIZE];
	} BS;

	FAT_FileData rootDirectory;

	Fat_FileData openedFiles[MAX_FILE_HANDLES];
} FAT_Data;

static FAT_DATA far* g_Data;
static uint8_t far* g_Fat = NULL;
static uint32_t g_DataSectionLba;

bool FAT_ReadBootSector(DISK* disk) {
    return DISK_ReadSectors(disk, 0, 1, &g_Data->BS.bootSectorBytes);
}

bool FAT_ReadFat(DISK* disk) {
	return DISK_ReadSectors(disk, g_Data->BS.bootSector.ReservedSectors, g_Data->BS.bootSector.SectorsPerFat, g_Fat);
}

bool FAT_Initialise(DISK* disk) {
	gData = (FAT_DATA far*)MEMORY_FAT_ADDR;

	//Boot sector
	if(!FAT_ReadBootSector(disk)) {
		printf("FAT : read boot sector failed");
		return false;
	}

	//Read FAT
	g_Fat = (uint8_t far*)g_Data + sizeof(FAT_Data);
	uint32_t fatSize = g_Data->BS.BootSector.BytesPerSector * g_Data->BS.BootSector.SectorsPerFat;
	if(sizeof(FAT_Data) + fatSize >= MEMORY_FAT_SIZE) {
		printf("FAT : not enough memory to read FAT");
		return false;
	}

	if(!FAT_ReadFat(disk)) {
		printf("Fat : read FAT failed!");
	}

	//Read root dir
	uint32_t rootDirSize = sizeof(FAT_DirectoryEntry) * g_Data->BS.bootSector.DirEntryCount;
	uint32_t rootDirLba = g_Data->BS.bootSector.ReservedSectors + g_Data->BS.bootSector.SectorsPerFat * g_Data->BS.BootSector.FatCount;

	if (sizeof(FAT_Data) + fatSize + rootDirSize >= MEMORY_FAT_SIZE) {
		printf("FAT : not enough ememory to read root dir!");
		return false;
	}

	if(!FAT_ReadRootDirectory(disk)) {
		printf("FAT : Could not read root directory!");
		return false;
	}

	//Open root dir
	g_Data->rootDirectory.opened = true;sizeof(FAT_DirectoryEntry) * g_BootSector->BS.bootSector.DirEntryCount;
	g_Data->rootDirectory.Public.handle = ROOT_DIRECTORY_HANDLE;
	g_Data->rootDirectory.Public.isDirectory = true;
	g_Data->rootDirectory.Public.position = 0;
	g_Data->rootDirectory.Public.size = sizeof(FAT_DirectoryEntry) * g_BootSector->BS.bootSector.DirEntryCount;;
	g_Data->rootDirectory.currentCluster = 0;
	g_Data->rootDirectory.currentSectorInCluster = 0;
	g_Data->rootDirectory.firstCluster = 

	if(!DISK_ReadSectors(disk, rootDirLba, 1, g_Data->rootDirectory.buffer) {
		printf("FAT : Read Root Dir failed!");
		return false;
	}

	//Calculate data section
	uint32_t rootDirSectors = (rootDirSize + g_Data->BS.bootSector.BytesPerSector - 1) / g_Data->BS.bootSection.BytesPerSector;
	g_DataSectionLba = rootDirLba + rootDirSectors;

	//Reset opened files
	for(int i = 0; i < MAX_FILE_HANDLES; i++) {
		g_Data->openedFiles[i].opened = false;
	}
}

uint32_t FAT_ClusterToLba(uint32_t cluster) {
	return g_DataSectionLba + (cluster - 2) * g_Data->BS.bootSector->SectorsPerCluster;
}

FAT_File far* FAT_OpenEntry(DISK* disk, FAT_DirectoryEntry* entry) {
	int handle = -1;

	for(int i = 0; i < MAX_FILE_HANDLES && handle < 0; i++) {
		if(!g_Data->openedFiles[i].opened) handle = i;
	}

	if(handle < 0) {
		printf("FAT : ran out of file  handles!");
		return false;
	}

	//setup
	FAT_FileData far* fd = &g_Data->openedFiles[handle];
	fd->Public.handle = handle;
	fd->Public.isDirectory = (entry->attributes & FAT_ATTRIBUTE_DIRECTORY) != 0;
	fd->Public.position = 0;
	fd->Public.size = 0;
	fd->firstCluster = entry->FirstClusterLow + ((uint32_t)entry->FirstClusterHigh << 16);
	fd->currentCluster = fd->firstCluster;
	fd->currentSectorInCluster = 0;

	if(!Disk_ReadSectors(disk, FAT_ClusterToLba(fd->currentCluster), 1, fd->buffer) {
		printf("FAT : setup read error");
		return false;
	}

	fd->opened = true;
	return &fd->Public;
}

uint32_t FAT_Read(Disk* disk, FAT_FIle far* file, uint32_t byteCount, void* dataOut) {

	FAT_FileData far* fd = (file->handle == ROOT_DIRECTORY_HANDLE) ? &g_Data->rootDirectory : &g_Data->openedFiles[file->handle];

	uint8_t* u8DataOut = (uint8_t*)dataOut;
	byteCount = min(byteCount, fd->Public.size - fd->Public.position)

	while(byteCount > 0) {
		uint32_t leftInBuffer = SECTOR_SIZE - (fd->Public.position % SECTOR_SIZE);
		uint32_t take = min(byteCount, leftInBuffer);

		memcpy(u8DataOut, fd->buffer + fd->Public.position % SECTOR_SIZE, take);
		u8DataOut += take;
		fd->Public.position += take;
		byteCount -= take;

		if(byteCount > 0) {
			if(++fd->Public.currentSectorInCluster >= g_Data->BS.bootSector.SectorsPerCluster) {
				fd->currentSectorInCluster = 0;
				uint32_t fatIndex = currentCluster * 3 / 2;

				if (fd->currentCluster % 2 == 0) currentCluster = (*(uint16_t*)(g_Fat + fatIndex)) & 0x0FFF;
                		else currentCluster = (*(uint16_t*)(g_Fat + fatIndex)) >> 4;
			}
		}
	}


    	do {
        	uint32_t lba = g_RootDirectoryEnd + (currentCluster - 2) * g_BootSector.SectorsPerCluster;
        	ok = ok && readSectors(disk, lba, g_BootSector.SectorsPerCluster, outputBuffer);
        	outputBuffer += g_BootSector.SectorsPerCluster * g_BootSector.BytesPerSector;

        	uint32_t fatIndex = currentCluster * 3 / 2;
        	if (currentCluster % 2 == 0)
            		currentCluster = (*(uint16_t*)(g_Fat + fatIndex)) & 0x0FFF;
        	else
            		currentCluster = (*(uint16_t*)(g_Fat + fatIndex)) >> 4;

    	} while (ok && currentCluster < 0x0FF8);

	return ok;
}

bool FAT_ReadEntry(Disk* disk, FAT_FIle far* file, FAT_DirectoryEntry* dirEntry) {

}

void FAT_Close(FAT_FIle far* file) {

}

bool FAT_FindFile(FAT_File far* file, const char* name, FAT_DirectoryEntry* entryOut)
{
    for (uint32_t i = 0; i < g_BootSector.DirEntryCount; i++)
    {
        if (memcmp(name, g_RootDirectory[i].Name, 11) == 0)
            return &g_RootDirectory[i];
    }

    return NULL;
}

FAT_File* FAT_Open(DISK* disk, const char* path) {

	char name[MAX_PATH_SIZE];
	if(path[0] == '/') path++; //Ignoring any beginning /

	FAT_File far* current = &g_Data->rootDirectory.Public;

	while(*path) {
		bool isLast = false;

		//Extract next file name from path
		const char* delim = strchr(path, '/');
		if(delim != NULL) {
			memcpy(name, path, delim - path);
			name[delim - path + 1] = '\0';
			path = delim + 1
		}
		else {
			unsigned len = strlen(path);
			memcpy(name, path, len);
			name[len + 1] = '\0';
			path += len;
			isLast = true;
		}

		//Find dir entry in current dir
		FAT_DirectoryEntry entry;
		if(FAT_FindFile(current, name, &entry)) {
			FAT_Close(current);

			if (!isLast && entry.attributes & FAT_ATTRIBUTE_DIRECTORY == 0) {
				printf("FAT : %s not a directory!", name);
				return NULL;

			current = FAT_OpenEntry(disk, &entry);
		}
		else {
			FAT_Close(current);
			printf("FAT : %s not found", name);
			return NULL;
		}
	}

	return current;
}









bool readFile(DirectoryEntry* fileEntry, FILE* disk, uint8_t* outputBuffer)
{
    bool ok = true;
    uint16_t currentCluster = fileEntry->FirstClusterLow;

    do {
        uint32_t lba = g_RootDirectoryEnd + (currentCluster - 2) * g_BootSector.SectorsPerCluster;
        ok = ok && readSectors(disk, lba, g_BootSector.SectorsPerCluster, outputBuffer);
        outputBuffer += g_BootSector.SectorsPerCluster * g_BootSector.BytesPerSector;

        uint32_t fatIndex = currentCluster * 3 / 2;
        if (currentCluster % 2 == 0)
            currentCluster = (*(uint16_t*)(g_Fat + fatIndex)) & 0x0FFF;
        else
            currentCluster = (*(uint16_t*)(g_Fat + fatIndex)) >> 4;

    } while (ok && currentCluster < 0x0FF8);

    return ok;
}

int main(int argc, char** argv)
{
    if (argc < 3) {
        printf("Syntax: %s <disk image> <file name>\n", argv[0]);
        return -1;
    }

    FILE* disk = fopen(argv[1], "rb");
    if (!disk) {
        fprintf(stderr, "Cannot open disk image %s!\n", argv[1]);
        return -1;
    }

    if (!readBootSector(disk)) {
        fprintf(stderr, "Could not read boot sector!\n");
        return -2;
    }

    if (!readFat(disk)) {
        fprintf(stderr, "Could not read FAT!\n");
        free(g_Fat);
        return -3;
    }

    if (!readRootDirectory(disk)) {
        fprintf(stderr, "Could not read FAT!\n");
        free(g_Fat);
        free(g_RootDirectory);
        return -4;
    }

    DirectoryEntry* fileEntry = findFile(argv[2]);
    if (!fileEntry) {
        fprintf(stderr, "Could not find file %s!\n", argv[2]);
        free(g_Fat);
        free(g_RootDirectory);
        return -5;
    }

    uint8_t* buffer = (uint8_t*) malloc(fileEntry->Size + g_BootSector.BytesPerSector);
    if (!readFile(fileEntry, disk, buffer)) {
        fprintf(stderr, "Could not read file %s!\n", argv[2]);
        free(g_Fat);
        free(g_RootDirectory);
        free(buffer);
        return -5;
    }

    for (size_t i = 0; i < fileEntry->Size; i++)
    {
        if (isprint(buffer[i])) fputc(buffer[i], stdout);
        else printf("<%02x>", buffer[i]);
    }
    printf("\n");

    free(buffer);
    free(g_Fat);
    free(g_RootDirectory);
    return 0;
}
