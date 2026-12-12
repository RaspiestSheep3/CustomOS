#include "disk.h"
#include "fat.h"
#include "stdint.h"
#include "stdio.h"

static uint8_t fatClusterTable[9 * ((uint16_t)BYTES_PER_SECTOR)];
static uint8_t rootDirBuffer[14 * ((uint16_t)BYTES_PER_SECTOR)];
static FAT_File* rootDirPointer;

bool FAT_GenerateFATChildren(DISK* disk, FAT_File* parent, FAT_File* childrenBuffer, uint8_t* index, bool isRootDir) {
	//printf("FAT - Carrying out FAT_GenerateFATChildren for %s", parent->name);
	//printf("");

	for(uint16_t i = 0; i < MAX_FILES_PER_DIR; i++) parent->children[i] = NULL;

	//Step 1 - open the FAT cluster table
	if(isRootDir) {
		if(!DISK_OpenFATTable(disk, fatClusterTable)) {
			printf("FAT - Failed to read FAT Table!");
			return false;
		}
	}

	//Step 2 - using the parent, find all child files in the folder
	//for (uint16_t i = 0; i < 14 * ((uint16_t)BYTES_PER_SECTOR); i++) rootDirBuffer[i] = 0;

	uint8_t* activeDirBuffer;
	uint16_t bufferSize;

	if(isRootDir) {
		for (uint16_t i = 0; i < 14 * ((uint16_t)BYTES_PER_SECTOR); i++) rootDirBuffer[i] = 0;

		//uint8_t dirBuffer[14 * BYTES_PER_SECTOR];
		DISK_ReadSectors(disk, 19, 14, rootDirBuffer);
		activeDirBuffer = rootDirBuffer;
		bufferSize = 14 * BYTES_PER_SECTOR;
	}
	else {
		//printf("FAT - Starting cluster : %u", parent->startingCluster);
		//printf("");

		uint8_t subDirBuffer[((uint16_t)FAT_FILE_ENTRY_SIZE) * ((uint16_t)MAX_FILES_PER_DIR)] = {0};
		//printf("FAT - Sub dir size : %u", ((uint16_t)FAT_FILE_ENTRY_SIZE) * ((uint16_t)MAX_FILES_PER_DIR));
		bool result = DISK_ReadSectorsWithFAT(disk, fatClusterTable, parent->startingCluster, subDirBuffer);

		if(!result) {
			printf("FAT : Could not read %s", parent->name);
			return false;
		}
		activeDirBuffer = subDirBuffer;
		bufferSize = ((uint16_t)FAT_FILE_ENTRY_SIZE) * ((uint16_t)MAX_FILES_PER_DIR);
	}

	uint16_t startPointer = 0;
	uint16_t processCounter = 0;
	while(startPointer < bufferSize && activeDirBuffer[startPointer]) {
		uint8_t attributes = activeDirBuffer[startPointer + 11];

		if(((attributes & 0x0F) != 0x0F) && (activeDirBuffer[startPointer] != '.')) { //Checking if long file entry
			//Generating the child informration
			FAT_File* child = &childrenBuffer[*index];
			(*index)++;

			child->isDirectory = ((attributes & 0x10) == 0x10);
			//printf("Is directory : %u", child->isDirectory);

			//8.3 Name formatting
			strcpy(child->name, activeDirBuffer + startPointer);
			child->name[11] = '\0';

			//Finding starting entry of child
			uint8_t startingLocationBytes[2];
			startingLocationBytes[0] = activeDirBuffer[startPointer + 26];
			startingLocationBytes[1] = activeDirBuffer[startPointer + 27];
			child->startingCluster = (uint16_t)startingLocationBytes[1] * 256 + startingLocationBytes[0];

			if(child->isDirectory) FAT_GenerateFATChildren(disk, child, childrenBuffer, index, false);
			else {
				for(uint16_t i = 0; i < MAX_FILES_PER_DIR; i++) child->children[i] = NULL;
			}

			parent->children[processCounter] = child;
			processCounter++;
		}

		startPointer += FAT_FILE_ENTRY_SIZE;
	}

	if(isRootDir) rootDirPointer = parent;

	return true;

}

void FAT_DisplayFileLayout(FAT_File* parent, uint8_t depth) {
	for(int i = 0; i < depth; i++) puts("    ");
	printf("%s", parent->name);

	for(int i = 0; i < MAX_FILES_PER_DIR; i++) {
		if(parent->children[i]) FAT_DisplayFileLayout(parent->children[i], depth+1);
	}
}

bool FAT_FormatFileName(const char* rawFilePath, char far* out) {
	uint16_t outPointer = 0;
	uint8_t entryLen = 0;
	uint8_t extensionLen = 0;
	bool managingExtension = false;

	for(int i = 0; i < MAX_FILE_NAME_LEN; i++) out[i] = '\0';

	while(outPointer < MAX_FILE_NAME_LEN) {
		char currentChar = *rawFilePath;
		if(currentChar == '\0') return true;

		if(currentChar == '/') {
			//We're going into a subdir
			while(entryLen + extensionLen < 11) { //This should handle both dirs and files
				out[outPointer] = ' ';
                                outPointer++;
                                entryLen++;
			}

			out[outPointer] = '/';
			outPointer++;

			managingExtension = false;
			entryLen = 0;
			extensionLen = 0;

		}
		else {
			if(currentChar == '.') {
				//File extension management
				while(entryLen < 8) {
					out[outPointer] = ' ';
					outPointer++;
					entryLen++;
				}

				managingExtension = true;
			}
			else {
				//Normal char
				if(currentChar >= 'a' && currentChar <= 'z') out[outPointer] = currentChar - ('a' - 'A'); //Capitalisation
				else out[outPointer] = currentChar;

				if(managingExtension) extensionLen++;
				else entryLen++;

				outPointer++;
			}
		}

		rawFilePath++;
	}

	printf("FAT - %s is too long", rawFilePath);
	return false;
}

bool FAT_ReadFile(DISK* disk, const char* rawFilePath, void far* out) {
	FAT_File* file = rootDirPointer;
	//printf("FAT - Starting name = %s", file->name);
	char filePath[MAX_FILE_NAME_LEN];
	FAT_FormatFileName(rawFilePath, filePath);

	//printf("FAT - Formatted file name : |%s|", filePath);

	char dirName[MAX_FOLDER_NAME_LEN] = {'\0'};
	uint16_t filePathCounter = 0;
	uint16_t filePathLength = strlen(filePath);
	uint16_t dirNameCounter = 0;

	while(filePathCounter <= filePathLength) {
		//printf("Character : %c", filePath[filePathCounter]);

		if((filePathCounter == filePathLength) || (filePath[filePathCounter] == '/')) {
			dirName[dirNameCounter] = '\0';
			bool found = false;
			for(int i = 0; i < MAX_FILES_PER_DIR; i++) {
				if(strcmp(dirName, file->children[i]->name) == 0) {
					found = true;
					//printf("FAT - Chainging file*");
					file = file->children[i];
					break;
				}
			}

			if(!found) {
				printf("FAT - Could not find %s in %s", dirName, file->name);
				return false;
			}
			for(int i = 0; i < MAX_FOLDER_NAME_LEN; i++) dirName[i] = '\0';
			dirNameCounter = 0;
		}

		else {
			dirName[dirNameCounter] = filePath[filePathCounter];
			dirNameCounter++;
		}

		filePathCounter++;

	}

	//printf("FAT - Looking at %s", file->name);
	return DISK_ReadSectorsWithFAT(disk, fatClusterTable, file->startingCluster, out);
}
