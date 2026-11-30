#include "disk.h"
#include "x86.h"
//#include "stdbool.h"

uint8_t DISK_Initialise(DISK* disk, uint8_t driveNumber)
{
	uint8_t driveType;
	uint16_t cylinders, sectors, heads;


	disk->id = driveNumber;
	if(!x86_Disk_GetDriveParams(disk->id, &driveType, &cylinders, &sectors, &heads)) return 0;

	disk->id = driveNumber;
	disk->cylinders = cylinders;
	disk->sectors = sectors;
	disk->heads = heads;

	return 1;
}

void DISK_LBAToCHS(DISK* disk, uint32_t lba, uint16_t* cylinderOut, uint16_t* sectorOut, uint16_t* headOut)
{
	*sectorOut = (lba % disk->sectors) + 1;
	*cylinderOut = (lba / disk->sectors) / disk->heads;
	*headOut = (lba / disk->sectors) % disk->heads;
}

bool DISK_ReadSectors(DISK* disk, uint32_t lba, uint8_t sectors, void far* dataOut)
{
	int i = 0;
	uint16_t cylinder, sector, head;
	DISK_LBAToCHS(disk, lba, &cylinder, &sector, &head);

	for (i = 0; i < 3; i++)
	{
		if(x86_Disk_Read(disk->id, cylinder, head, sector, sectors, dataOut)) return true;

		x86_Disk_Reset(disk->id);
	}

	return false;
}
