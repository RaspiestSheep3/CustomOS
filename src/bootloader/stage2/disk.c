#include "disk.h"
#include "string.h"

void LBAToCHS(uint32_t lba, uint16_t *cylinder, uint16_t *head, uint16_t *sector) {
	*cylinder = lba / (HEADS_PER_CYLINDER * SECTORS_PER_TRACK);
	*head = (lba % (HEADS_PER_CYLINDER * SECTORS_PER_TRACK)) / SECTORS_PER_TRACK;
	*sector = (lba % SECTORS_PER_TRACK) + 1;
}

bool DISK_OpenFile(DISK* disk, const char* fileName, void far* out) {
	//Step 1 - format file name
	char formattedFileName[12];
	uint8_t readPointer = 0;
	uint8_t writePointer = 0;
	while(fileName[readPointer]) {
		//printf("Char : %c, pointer : %u", *fileName, pointer);

		if(fileName[readPointer] >= 'a' && fileName[readPointer] <= 'z') formattedFileName[writePointer] = fileName[readPointer] - 32; //Capitilising lowercase
		else {
			if(fileName[readPointer] == '.') {
				while(writePointer < 8) {
					formattedFileName[writePointer] = ' ';
					writePointer++;
				}

				writePointer--; //Correcting for the ++ later;
			}
			else formattedFileName[writePointer] = fileName[readPointer];
		}

		writePointer++;
		readPointer++;

	}

	formattedFileName[11] = '\0';

	printf("Formatted file name : |%s|", formattedFileName);

	//Step 2 - read the root directory
	uint8_t rootDir[14 * BYTES_PER_SECTOR];
	if(!DISK_ReadSectors(disk, 19, 14, rootDir)) {
		printf("FAT : Issue reading root dir!");
		return false;
	}

	//Step 2 - locate the file name in the root directory
	uint32_t rootDirLetterPointer = 0;
	uint8_t letterPointer = 0;
	uint8_t strLen = strlen(formattedFileName);
	bool foundEntry = false;
	while(!foundEntry && rootDirLetterPointer < 14 * BYTES_PER_SECTOR) {
		if(formattedFileName[letterPointer] == rootDir[rootDirLetterPointer]) {
			letterPointer++;

			if(letterPointer == strLen) {
				foundEntry = true;
				break;
			}
			else rootDirLetterPointer++;
		}

		else {
			rootDirLetterPointer -= letterPointer;
			letterPointer = 0;
			rootDirLetterPointer += FAT_FILE_ENTRY_SIZE;
		}
	}

	if(!foundEntry) {
		printf("FAT : Could not find %s in root directory", formattedFileName);
		return false;
	}

	//Step 3 - loading in the FAT cluster table
        uint8_t fatClusterTable[9 * BYTES_PER_SECTOR];
        if(!DISK_ReadSectors(disk, 1, 9, fatClusterTable)) {
                printf("FAT : Could not load cluster table");
                return false;
        }

	//Step 4 - get the starting entry
	uint8_t startingLocationBytes[2];
	startingLocationBytes[0] = rootDir[rootDirLetterPointer + 16];
	startingLocationBytes[1] = rootDir[rootDirLetterPointer + 17];
	int startingCluster = (uint16_t)startingLocationBytes[1] * 256 + startingLocationBytes[0];
	bool continueReadingClusters = true;

	uint8_t far* currentOut = (uint8_t far*)out;
	printf("Starting cluster : %u", startingCluster);

	while(continueReadingClusters) {
		int startingLba = FAT_DATA_START_CLUSTER + (startingCluster - 2) * SECTORS_PER_CLUSTER;

		if(!DISK_ReadSectors(disk, startingLba, 1, currentOut)) {
			printf("FAT : Get starting entry failed! LBA : %u", startingLba);
			return false;
		}

		//Step 5 - reading the FAT cluster table
		int fatOffset = startingCluster * 3/2;
		uint16_t importantBits = fatClusterTable[fatOffset + 1] * 256 + fatClusterTable[fatOffset];

		uint16_t shiftedBits = 0;
		if(startingCluster % 2 == 0) {
			//Even => lower bits
			shiftedBits = importantBits & 0x0FFF;
		}
		else {
			//Odd => upper bits
			shiftedBits = importantBits >> 4;
		}

		printf("Shifted bits : %u", shiftedBits);
		if(shiftedBits == 0xFFF) return true;
		startingCluster = shiftedBits;
		currentOut += BYTES_PER_SECTOR;
	}

	return true;
}

bool DISK_ReadSectors(DISK* disk, uint32_t startingLba, uint8_t numSectors, void far* out) {
	uint16_t cylinder, head, sector;
	LBAToCHS(startingLba, &cylinder, &head, &sector);

	return(x86_Disk_Read(disk->diskID, cylinder, head, sector, numSectors, out));
}
