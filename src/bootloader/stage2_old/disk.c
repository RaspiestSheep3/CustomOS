#include "disk.h"
#include "string.h"

void LBAToCHS(uint32_t lba, uint16_t *cylinder, uint16_t *head, uint16_t *sector) {
        *cylinder = lba / (HEADS_PER_CYLINDER * SECTORS_PER_TRACK);
        *head = (lba % (HEADS_PER_CYLINDER * SECTORS_PER_TRACK)) / SECTORS_PER_TRACK;
        *sector = (lba % SECTORS_PER_TRACK) + 1;
}

bool DISK_ReadSectors(DISK* disk, uint32_t startingLba, uint8_t numSectors, void far* out) {
	uint16_t cylinder, head, sector;
	LBAToCHS(startingLba, &cylinder, &head, &sector);

	return(x86_Disk_Read(disk->diskID, cylinder, head, sector, numSectors, out));
}

bool DISK_OpenFATTable(DISK* disk, void far* out) {
	if(!DISK_ReadSectors(disk, 1, 9, out)) {
		printf("DISK : Issue reading fat table!");
		return false;
	}

	return true;
}

bool DISK_ReadSectorsWithFAT(DISK* disk, uint8_t* fatClusterTable, uint16_t startingCluster, void far* out) {
	bool continueReadingClusters = true;

	uint8_t far* currentOut = (uint8_t far*)out;
	//printf("Starting cluster : %u", startingCluster);

	while(continueReadingClusters) {
		int startingLba = FAT_DATA_START_CLUSTER + (startingCluster - 2) * SECTORS_PER_CLUSTER;

		if(!DISK_ReadSectors(disk, startingLba, 1, currentOut)) {
			printf("DISK : Get starting entry failed! LBA : %u", startingLba);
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

		//printf("Shifted bits : %u", shiftedBits);
		if(shiftedBits == 0xFFF) return true;
		startingCluster = shiftedBits;
		currentOut += BYTES_PER_SECTOR;
	}

	return true;
}
