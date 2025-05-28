#include "shredder.h"


int getConf()


{


	char conf1, confU1, conf2, confU2;
	DEBUGLOGSTATUS("Getting confirmation from the user.\n");
	printf("Are you sure you want to delete these files? They will be unrecoverable! [Y/n]: ");
	scanf("%c", &conf1);
	confU1 = toupper(conf1);
	if ( confU1 != 'Y' )
		return 0;
	printf("This is your last warning! These files will be unrecoverable! [Y/n]: ");
	scanf("\n%c", &conf2);
	confU2 = toupper(conf2);
	if ( confU2 != 'Y' )
		return 0;
	return 1;


}  //  int getConf()


int main(

	int argc, 
	char** argv


	)


{


	if ( argc < 2 )


	{
	


		DEBUGLOGBAD("Not enough arguments provided by the user: given: %d required: %d\n", argc, 2);
		printf("Usage: %s [FILES]\n", argv[0]);

	
	}


	int result = getConf();
	if ( !result )


	{


		DEBUGLOGSTATUS("The user did not give double confirmation. Aborting.\n");
		printf("Aborting...\n");
		return 0;


	}  //  if ( !result )


	DEBUGLOGSTATUS("Running program.\n");


	// unsigned char buf[32];
	// randomBytes(buf, sizeof(buf));
	// write(1, buf, sizeof(buf));

	int counter = 1;


	while ( counter < argc )


	{


		if ( checkIfFileExists(argv[counter]) == -1 )


		{


			printf("Error: file %s does not exist.\n", argv[counter]);
			counter++;
			continue;


		}  //  if ( checkIfFileExists(argv[counter]) == -1 )


		SHREDDERFILE ShredderFile;


		if ( OpenFile(argv[counter], "rb+", &ShredderFile) == -1 )


		{


			DEBUGLOGBAD("Unable to open file %s.\n", argv[counter]);
			printf("Error while opening file %s: ", argv[counter]);
			

			switch ( errno )


			{


			case EACCES:
				// DEBUGLOGBAD("Invalid permissions.\n"); 
				printf("Invalid permissions.\n"); 
				break;
			case EISDIR:
				// DEBUGLOGBAD("Is directory.\n"); 
				printf("Is directory.\n"); 
				break;
			default:
				// DEBUGLOGBAD("Unknown.\n"); 
				printf("Unknown.\n"); 

			}  //  switch ( errno )


			counter++;
			continue;


		}  //  if ( OpenFile(argv[counter], "rb", &ShredderFile) == -1 )


		if ( ShredFile(&ShredderFile) == -1 )


		{


			DEBUGLOGBAD("Unable to shred file %s.\n", argv[counter]);
			printf("Error while shredding file %s\n", argv[counter]);


		}  //  if ( ShredFile(&ShredderFile) ) 


		if ( CloseFile(&ShredderFile) == -1 )


		{


			DEBUGLOGBAD("Unable to close file %s.\n", argv[counter]);
			printf("Error while closing file %s\n", argv[counter]);
			counter++;
			continue;


		}  //  if ( CloseFile(&ShredderFile) == -1 )


		counter++;


	}  //  while ( counter < argc )


}  //  int main(int argc, char** argv)

