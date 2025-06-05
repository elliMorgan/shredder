#include "shredder.h"


int RemoveDirectory(PSHREDDERDIR pShredderDir)


{


	if ( !pShredderDir->name || !pShredderDir->dir )


	{


		DEBUGLOGBAD("Empty PSHREDDERFILE provided, returning.\n");
		return -1;


	}  //  if ( !pShredderDir->name || !pShredderDir->dir )


	return remove(pShredderDir->name);


}  //  int RemoveFile(char *file)


int RemoveFile(PSHREDDERFILE pShredderFile)


{


	if ( !pShredderFile->name || !pShredderFile->file )


	{


		DEBUGLOGBAD("Empty PSHREDDERFILE provided, returning.\n");
		return -1;


	}  //  if ( !pShredderFile->name || !pShredderFile->file )


	return remove(pShredderFile->name);


}  //  int RemoveFile(char *file)


int checkIfFileExists(char *file)


{


	DEBUGLOGSTATUS("Checking to see if %s does not exist.\n", file);
	if ( access(file, F_OK) != 0 )


	{


		DEBUGLOGBAD("%s does not exist.\n", file);		
		return -1;


	}  //  if ( access(file, F_OK) != 0 )


	DEBUGLOGGOOD("%s exists.\n", file);		
	return 0;


}  //  int checkIfFileExists(char *file)


int isDirectory(char *filepath)


{


	struct stat statbuf;
	if ( stat(filepath, &statbuf) != 0 )
		return 0;
	return S_ISDIR(statbuf.st_mode);


}  //  int isDirectory(char *filepath)


int OpenDirectory(char* directory, PSHREDDERDIR pShredderDir)


{



	DEBUGLOGSTATUS("Opening directory %s\n", directory);
	DIR* d = opendir(directory);


	if ( d != NULL )


	{


		DEBUGLOGGOOD("File %s successfully opened with mode\n", directory);
		pShredderDir->dir = d;
		pShredderDir->name = directory;
		return 0;


	}  //  if ( f != NULL )


	DEBUGLOGBAD("Failed while opening %s\n", directory);
	return -1;


} //  int OpenDirectory(char* directory, PSHREDDERDIR pShredderDir)


int CloseDirectory(PSHREDDERDIR pShredderDir)


{


	DEBUGLOGSTATUS("Closing directory %s\n", pShredderDir->name);


	if ( !pShredderDir->name || !pShredderDir->dir )


	{


		DEBUGLOGBAD("Empty PSHREDDERFILE provided, returning.");
		return -1;


	}  //  if ( !pShredderDir->name || !pShredderDir->dir )


	int ret = closedir(pShredderDir->dir);


	if ( ret == 0 )


	{


		DEBUGLOGGOOD("Closed directory %s\n", pShredderDir->name);


	}  //  if ( ret == 0 )


	else
	

	{

	
		DEBUGLOGBAD("Error when closing directory %s\n", pShredderDir->name);


	}  //  else	


	return ret;


}  //  int CloseDirectory(PSHREDDERDIR pShredderDir)


int OpenFile(char* file, char* fileMode, PSHREDDERFILE pShredderFile)


{



	DEBUGLOGSTATUS("Opening file %s mode %s\n", file, fileMode);
	FILE* f = fopen(file, fileMode);
	if ( f != NULL )


	{


		DEBUGLOGGOOD("File %s successfully opened with mode %s\n", file, fileMode);
		pShredderFile->file = f;
		pShredderFile->name = file;
		pShredderFile->size = getFileSize(pShredderFile);
		return 0;


	}  //  if ( f != NULL )


	DEBUGLOGBAD("Failed while opening %s with mode %s\n", file, fileMode);
	return -1;


} //  int OpenFile(char* file, char* fileMode, PSHREDDERFILE pShredderFile)


long getFileSize(PSHREDDERFILE pShredderFile)


{


	DEBUGLOGSTATUS("Getting the file size of file %s\n", pShredderFile->name);
	long originalPos; 


	if ( !pShredderFile->name || !pShredderFile->file )


	{


		DEBUGLOGBAD("Empty PSHREDDERFILE provided, returning.");
		return -1;


	}  //  if ( !pShredderFile->name || !pShredderFile->file )

	if ( ( originalPos = ftell(pShredderFile->file) ) == -1 )


	{


		DEBUGLOGBAD("Could not get the original file position of file %s\n", pShredderFile->name);
		return -1;


	}  //  if ( ( originalPos = ftell(pShredderFile->file) ) == -1 )


	DEBUGLOGGOOD("Found the original position of file %s: %ld\n", pShredderFile->name, originalPos);


	if ( fseek(pShredderFile->file, 0, SEEK_END) == -1 )


	{


		DEBUGLOGBAD("Could not set the file position of file %s to the end of the file\n", pShredderFile->name);
		return -1;		


	}  //  if ( fseek(f, 0, SEEK_END) )


	DEBUGLOGGOOD("Set the position of file %s to the end of the file.\n", pShredderFile->name);


	long size;


	if ( ( size = ftell(pShredderFile->file) ) == -1 )


	{


		DEBUGLOGBAD("Could not get the current file position of file %s\n", pShredderFile->name);
		return -1;


	}  //  if ( ( originalPos = ftell(pShredderFile->file) ) == -1 )


	DEBUGLOGGOOD("Gotten the size of file %s: %ld.\n", pShredderFile->name, size);


	if ( fseek(pShredderFile->file, originalPos, SEEK_SET) == -1 )


	{


		DEBUGLOGBAD("Could not set the file position of file %s to the original position of the file: %ld.\n", pShredderFile->name, originalPos);
		return -1;


	}  //  if ( fseek(f, 0, SEEK_END) )


	DEBUGLOGGOOD("Set the position of file %s to the original position of the file: %ld.\n", pShredderFile->name, originalPos);
	pShredderFile->size = size;
	return size;


}  //  long getFileSize(PSHREDDERFILE pShredderFile)


size_t WriteToFile(PSHREDDERFILE pShredderFile, void* buf, size_t nmemb, size_t size)


{


	DEBUGLOGSTATUS("Writing %d bytes to file %s(%d members, %d bytes/member)\n", nmemb*size, pShredderFile->name, nmemb, size);
	

	if ( !pShredderFile->name || !pShredderFile->file )


	{


		DEBUGLOGBAD("Empty PSHREDDERFILE provided, returning.\n");
		return -1;


	}  //  if ( !pShredderFile->name || !pShredderFile->file )


	size_t ret = fwrite(buf, size, nmemb, pShredderFile->file);


	if ( ret*size != nmemb*size )

	{


		DEBUGLOGBAD("The amount written (%d bytes) to file %s was not equal to the amount the program was supposed to write(%d bytes)\n", ret*size, pShredderFile->name, nmemb*size);
		return -1;


	}  //  if ( written != nmemb*size )


	else


	{


		DEBUGLOGGOOD("Wrote %d bytes to file %s\n", ret, pShredderFile->name);


	}  //  else


	pShredderFile->size = getFileSize(pShredderFile);
	return ret;


}  //  size_t WriteToFile(PSHREDDERFILE pShredderFile, void* buf, size_t nmemb, size_t size)


size_t ReadFromFile(PSHREDDERFILE pShredderFile, void* buf, size_t nmemb, size_t size)


{


	DEBUGLOGSTATUS("Reading %d bytes from file %s\n", nmemb*size, pShredderFile->name);
	

	if ( !pShredderFile->name || !pShredderFile->file )


	{


		DEBUGLOGBAD("Empty PSHREDDERFILE provided, returning.");
		return -1;


	}  //  if ( !pShredderFile->name || !pShredderFile->file )


	size_t ret = fread(buf, size, nmemb, pShredderFile->file);


	if ( ret*size != nmemb*size )

	{


		DEBUGLOGBAD("The amount read (%d bytes) to file %s was not equal to the amount the program was supposed to read(%d bytes)\n", ret*size, pShredderFile->name, nmemb*size);


	}  //  if ( written != nmemb*size )


	else


	{


		DEBUGLOGGOOD("Read %d bytes from file %s\n", ret, pShredderFile->name);


	}  //  else

	pShredderFile->size = getFileSize(pShredderFile);
	return ret;


}  //  size_t ReadFromFile(PSHREDDERFILE pShredderFile, void* buf, size_t nmemb, size_t size)


long CalcShreddedFileSize(PSHREDDERFILE pShredderFile, OPTIONS flags)


{

	DEBUGLOGSTATUS("Calculating the size of file %s when shredded.\n", pShredderFile->name);
	long size;
	if ( (pShredderFile->size % flags.pad) == 0 )
		size = pShredderFile->size;
	else
		size = (pShredderFile->size) + (flags.pad - (pShredderFile->size)%flags.pad);
	DEBUGLOGGOOD("Calculated the size of file %s when shredded: %ld.\n", pShredderFile->name, size);
	return size;


}  //  long CalcShreddedFileSize(long fileSize)


int CloseFile(PSHREDDERFILE pShredderFile)


{


	DEBUGLOGSTATUS("Closing file %s\n", pShredderFile->name);


	if ( !pShredderFile->name || !pShredderFile->file )


	{


		DEBUGLOGBAD("Empty PSHREDDERFILE provided, returning.");
		return -1;


	}  //  if ( !pShredderFile->name || !pShredderFile->file )


	int ret = fclose(pShredderFile->file);


	if ( ret == 0 )


	{


		DEBUGLOGGOOD("Closed file %s\n", pShredderFile->name);


	}  //  if ( ret == 0 )


	else
	

	{

	
		DEBUGLOGBAD("Error when closing file %s\n", pShredderFile->name);
		return -1;


	}  //  else	


	return ret;


}  //  int CloseFile(PSHREDDERFILE pShredderFile)


int ShredFileRound(PSHREDDERFILE pShredderFile, long amountToOverwrite)


{


	unsigned char buf[1024];
	int amountOverwritten = 0;
	int buf_i = 0;
	int writeRet = 0;
	DEBUGLOGSTATUS("Overwriting file %s with %ld bytes\n", pShredderFile->name, amountToOverwrite);
	DEBUGLOGSTATUS("Setting position of file %s to start\n", pShredderFile->name);
	if ( fseek(pShredderFile->file, 0, SEEK_SET) == -1 || ftell(pShredderFile->file) != 0 )


	{


		
		DEBUGLOGBAD("Unable to set file pointer to start of file: %s\n", pShredderFile->name);
		return -1;


	}  //  if ( fseek(pShredderFile->file, 0, SEEK_SET) == -1 )



	for ( amountOverwritten = 0, buf_i = 0; amountOverwritten < amountToOverwrite; amountOverwritten++)


	{


		if ( buf_i >= (int)sizeof(buf) )

		{

			// I know that this is bad, but when I attempted to arrange this
			// code an a coherent manner, it did not write all of the random
			// data.
			if ( (int)WriteToFile(pShredderFile, buf, buf_i, sizeof(unsigned char) )  == -1)


			{


				DEBUGLOGBAD("Unable to write to file %s.\n", pShredderFile->name);
				return -1;

			}  //  if ( WriteToFile(pShredderFile, buf, buf_i, sizeof(unsigned char) ) )


			buf_i = 0;


		}  //  if ( buf_i >= sizeof(buf) )


		buf[buf_i++] = Random8BitNumber();


	}  //  for ( amountOverwritten = 0, buf_i = 0; i < amountToOverwrite; i++)


	if ( buf_i && ( writeRet=WriteToFile(pShredderFile, buf, buf_i, sizeof(unsigned char) ) ) != -1 )


	{


		DEBUGLOGGOOD("Wrote last %d bytes to file %s.\n", buf_i, pShredderFile->name);


	}  //  if ( buf_i )


	else if ( writeRet == -1 )


	{


			DEBUGLOGBAD("Unable to write to file %s\n", pShredderFile->name);
			return -1;


	}  //  else if ( writeRet == -1 )


	return amountOverwritten;


}  //  int ShredFileRound(PSHREDDERFILE pShredderFile, long amountToOverwrite)


int ShredFile(PSHREDDERFILE pShredderFile, OPTIONS flags)


{


	int round = 0;

	DEBUGLOGSTATUS("Calculating shredded file size for file %s\n", pShredderFile->name);
	long shreddedFileSize = CalcShreddedFileSize(pShredderFile, flags);
	DEBUGLOGGOOD("Calculated shredded file size for file %s: %ld\n", pShredderFile->name, shreddedFileSize);
	VERBOSEPRINT(flags, "Overwriting %s\n", pShredderFile->name);

	while ( round < flags.times )


	{


		VERBOSEPRINT(flags, "\t%s: Round (%d/%d)\n", pShredderFile->name, round+1, flags.times);
		DEBUGLOGSTATUS("Running shred #%d on file %s\n", round, pShredderFile->name);
		if ( ShredFileRound(pShredderFile, shreddedFileSize) == -1 )


		{


			DEBUGLOGBAD("Unable to run shred #%d on file %s.\n", round, pShredderFile->name);
			return -1;


		}  //  if ( ShredFileRound(pShredderFile) == -1 )


		round++;
		DEBUGLOGGOOD("Ran shred #%d on file %s\n", round, pShredderFile->name);


	}  //  while ( round < TIMES )


	VERBOSEPRINT(flags, "Overwrote %s\n", pShredderFile->name);


	return 1;


}  //  int ShredFile(PSHREDDERFILE pShredderFile, OPTIONS flags)

