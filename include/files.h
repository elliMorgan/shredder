#ifndef FILES_H
#define FILES_H


#include <shredder.h>


#define MAX_FILE_NAME_SIZE 258


typedef struct _SHREDDERFILE


{


	FILE* file;
	char* name;
	long size;


} SHREDDERFILE, *PSHREDDERFILE;


typedef struct _SHREDDERDIR


{


	DIR* dir;
	char* name;


} SHREDDERDIR, *PSHREDDERDIR;


int RemoveDirectory(PSHREDDERDIR pShredderDir);
int RemoveFile(PSHREDDERFILE pShredderFile);
int checkIfFileExists(char *file);
int isDirectory(char *filepath);
int OpenDirectory(char* directory, PSHREDDERDIR pShredderDir);
int CloseDirectory(PSHREDDERDIR pShredderDir);
int OpenFile(char* file, char* fileMode, PSHREDDERFILE pShredderFile);
long getFileSize(PSHREDDERFILE pShredderFile);
size_t WriteToFile(PSHREDDERFILE pShredderFile, void* buf, size_t nmemb, size_t size);
size_t ReadFromFile(PSHREDDERFILE pShredderFile, void* buf, size_t nmemb, size_t size);
long CalcShreddedFileSize(PSHREDDERFILE pShredderFile, OPTIONS flags);
int CloseFile(PSHREDDERFILE pShredderFile);
int ShredFile(PSHREDDERFILE pShredderFile, OPTIONS flags);

#endif

