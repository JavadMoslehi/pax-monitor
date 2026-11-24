#include "../Inc/FileManagement.h"
//==================================================================================================
FileManagement* fileManagement_createFile(char* fileName) {
	FileManagement* fileManagement = (FileManagement *)malloc(sizeof(FileManagement));
	strcpy(fileManagement->fileName, fileName);
	fileManagement->fileHandle = open(fileName, O_RDWR | O_CREATE);
	if (fileManagement->fileHandle >= 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "file %s created successfully", fileName);
		return fileManagement;		
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "file %s did not create successfully", fileName);
		free(fileManagement);
		return NULL;
	}
}
FileManagement* fileManagement_openFile(char* fileName) {
	FileManagement* fileManagement = (FileManagement*)malloc(sizeof(FileManagement));
	strcpy(fileManagement->fileName, fileName);
	fileManagement->fileHandle = open(fileName, O_RDWR);
	if (fileManagement->fileHandle >= 0) {
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "file %s opened successfully", fileName);

		return fileManagement;
	}
	else {
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "file %s did not open successfully", fileName);
		free(fileManagement);
		return NULL;
	}
}

void fileManagement_closeFile(FileManagement* thisFileManagement) {
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	if (thisFileManagement) {
		close(thisFileManagement->fileHandle);
		free(thisFileManagement);
		debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, "file %s closed successfully", thisFileManagement->fileName);
	}
}
long fileManagement_getOffset(DirectionOfMoveInFile directionOfMoveInFile, long numberOfBytes) {
	long offset = 0;
	switch (directionOfMoveInFile) {
	case DIRECTION_OF_MOVE_IN_FILE_BACKWARD:
		offset = DIRECTION_OF_MOVE_IN_FILE_BACKWARD * numberOfBytes;
		break;
	case DIRECTION_OF_MOVE_IN_FILE_STOP:
		offset = DIRECTION_OF_MOVE_IN_FILE_STOP * numberOfBytes;
		break;
	case DIRECTION_OF_MOVE_IN_FILE_FORWARD:
		offset = DIRECTION_OF_MOVE_IN_FILE_FORWARD * numberOfBytes;
		break;
	}
	return offset;
}
void fileManagement_deleteFile(FileManagement* thisFileManagement) {
	char szFileName[MAX_FILE_LENGTH] = { 0 };
	strcpy(szFileName, thisFileManagement->fileName);
	fileManagement_closeFile(thisFileManagement);
	fileManagement_deleteFileByName(szFileName);
}


void fileManagement_deleteFileByName(char* szFileName) {
	int i = remove(szFileName);
}
int fileManagement_readFromFile(FileManagement* thisFileManagement, void* buffer, int nLength) {
	int readBytes= read(thisFileManagement->fileHandle, (unsigned char*)buffer, nLength);
	return readBytes;
	//if (readBytes >= 0) {
	//	return readBytes;
	//}
	//else {
	//	return -1;
	//}
}

int fileManagement_writeInFile(FileManagement* thisFileManagement, void* buffer, int nLength) {
	int writtenBytes = write(thisFileManagement->fileHandle, (unsigned char *)buffer, nLength);
	return writtenBytes;
	//return (writtenBytes > 0);
}

long fileManagement_getFileSizeOnBytesByName(char* szFileName) {
	return filesize(szFileName);
}


long fileManagement_getFileSizeOnBytes(FileManagement* thisFileManagement) {
	return fileManagement_getFileSizeOnBytesByName(thisFileManagement->fileName);
}
int fileManagement_seekInFile(FileManagement* thisFileManagement, int offset, FileSeek fromWhere) {
	unsigned char uSeekW;
	int response;

	switch (fromWhere) {
	case FILE_SEEK_FROM_START:
		uSeekW = SEEK_SET;
		break;
	case FILE_SEEK_FROM_END:
		uSeekW = SEEK_END;
		break;
	default:
		uSeekW = SEEK_CUR;
		break;
	}

	response = seek(thisFileManagement->fileHandle, offset, uSeekW);
	return (response == 0);
}

int file_GetFileSize(FileManagement* thisFileManagement) {
	return fileManagement_getFileSizeByName(thisFileManagement->fileName);
}
int fileManagement_getFileSizeByName(char* szFileName) {
	return filesize(szFileName);
}

unsigned long fileManagement_getFileSize(char* i_lpszFileName) {
	long lSize = filesize(i_lpszFileName);
	if (lSize == -1)
		lSize = 0;
	return (DWORD)lSize;
}
void* fileManagement_allocateMemory(unsigned long i_dwMemorySize) {
	return (void *)malloc(i_dwMemorySize);
}


void fileManagement_freeMemory(void* i_pvAllocatedMemory) {
	free(i_pvAllocatedMemory);
}
int fileManagement_mulCreateFileName(char *i_lpszFileName) {
	return 0;
}
int fileManagement_renameFileIndex(char* i_lpszOldFileName, char* i_lpszNewFileName) {
	int fRet;
	char cOldFileName[24] = { 0 };
	char cNewFileName[24] = { 0 };

	strcpy(cOldFileName, i_lpszOldFileName);
	strcpy(cNewFileName, i_lpszNewFileName);
	fileManagement_mulCreateFileName(cOldFileName);
	fileManagement_mulCreateFileName(cNewFileName);
	fRet = fileManagement_renameFile(cOldFileName, cNewFileName);
	return fRet;
}
int fileManagement_renameFile(char* i_lpszOldFileName, char* i_lpszNewFileName) {
	
	FileManagement* pFile;
	FileManagement* pTempFile;
	unsigned char* pFileData = NULL;
	unsigned short wLen;
	unsigned long dwSegment = 512;
	unsigned long dwFileLen = fileManagement_getFileSize(i_lpszOldFileName);
	unsigned long i = 0;

	dwSegment = dwFileLen;
	if (!dwFileLen)
		return -1;

	pFileData = fileManagement_allocateMemory(dwSegment);


	pTempFile = fileManagement_createFile(i_lpszNewFileName);
	if (!pTempFile) {
		fileManagement_closeFile(pTempFile);
		return -1;
	}
	pFile = fileManagement_openFile(i_lpszOldFileName);
	wLen = (unsigned short)dwSegment;
	while (i < dwFileLen) {
		fileManagement_seekInFile(pFile, i, FILE_SEEK_FROM_START);
		fileManagement_readFromFile(pFile, pFileData, wLen);
		fileManagement_writeInFile(pTempFile, pFileData, wLen);

		i += wLen;
	}
	fileManagement_freeMemory(pFileData);
	fileManagement_closeFile(pFile);
	fileManagement_closeFile(pTempFile);
	fileManagement_deleteFileByName(i_lpszOldFileName);
	i_lpszOldFileName = NULL;

	return 0;
}

bool fileManagement_isExistFile(char* fileName) {
	FileManagement* fileManagement = (FileManagement*)NULL;
	fileManagement = fileManagement_openFile(fileName);
	if (fileManagement == NULL) {
		return false;
	}
	else {
		fileManagement_closeFile(fileManagement);
		return true;
	}
}
bool fileManagement_saveTransactionObjectWithoutPassword(FileManagement* fileManagement, Transaction* inputTransaction) {
	//========================================================================================================
	bool bRes;
	Transaction transaction = { 0 };
	char szPin[16 + 1] = { 0 };
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	strcpy(szPin, inputTransaction->encryptedPin1);
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	memset(inputTransaction->encryptedPin1, 0, sizeof(inputTransaction->encryptedPin1));
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	strcpy(inputTransaction->encryptedPin1, "xxxxxxxxxxxxxxxx");
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	memcpy(&transaction, inputTransaction, sizeof(Transaction));
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//========================================================================================================
	bRes = write(fileManagement->fileHandle, (unsigned char *)&transaction, sizeof(transaction));
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, "transaction wrote successfullty in ", "%s", fileManagement->fileName);
	//========================================================================================================
	memset(inputTransaction->encryptedPin1, 0, sizeof(inputTransaction->encryptedPin1));
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	strcpy(inputTransaction->encryptedPin1, szPin);
	debug_sendToPort(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
	//========================================================================================================
	
	return bRes;



}


