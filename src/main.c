#include <shredder.h>


enum EXIT_ERROR_CODES


{


	EXIT_USAGE=1,
	EXIT_HELP,
	EXIT_PROGRAM_FAILURE,


};


struct option const long_opts[] = 


{


	{"help", no_argument, NULL, 'h'},
	{"times", required_argument, NULL, 't'},
	{"pad", required_argument, NULL, 'p'},
	{"remove", no_argument, NULL, 'r'},
	{"ignore-warnings", no_argument, NULL, 'i'},
	{"verbose", no_argument, NULL, 'v'}


};


void help(char *progname)


{


	fprintf(stdout, "\
%s: Repeatedly overwrite the provided files, making the recovery virtually impossible, \n\
even with specialized software, or very expensive hardware.\n\
\n", progname);
	fprintf(stdout, "\
	-h, --help Display this message and exit.\n\
	-t, --times Overwrite file/s N times instead of default(%d).\n\
	-p, --pad Pad the shredded file to N bytes instead of default(%d).\n\
	-r, --remove Remove the file/s provided once shredding is complete.\n\
	-i, --ignore-warnings Ignore the warnings and immediately destroy the files.\n\
	-v, --verbose Display the current progress and status of the program.\n\
", TIMES, PADDINGSIZE);


}  //  void help(char *progname)


void e_help(char *progname)


{


	help(progname);
	exit(EXIT_HELP);


}  //  void e_help(char *progname)


void usage(char *progname)


{


	printf("Usage: %s [OPTIONS] [FILES]\n", progname);
	help(progname);


}  //  void usage()


void e_usage(int exit_code, char *progname)


{


	usage(progname);
	exit(exit_code);


}  //  void e_usage(int exit_code)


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


	int currentFlag;
	OPTIONS flags = {TIMES, PADDINGSIZE, false, false, false};
	while ( (currentFlag=getopt_long(argc, argv, "ivhrt:p:", long_opts, NULL)) != -1 )


	{


		switch ( currentFlag )


		{


		case 'h':
			e_help(argv[0]);
			break;
		case 't':
			if ( !isInt(optarg) )


			{


				fprintf(stderr, "%s: Invalid number: %s\n", argv[0], optarg);
				e_usage(EXIT_PROGRAM_FAILURE, argv[0]);


			}  //  if ( !isInt(optarg) )
			flags.times = atoi(optarg);
			break;
		case 'p':
			if ( !isInt(optarg) )


			{


				fprintf(stderr, "%s: Invalid number: %s\n", argv[0], optarg);
				e_usage(EXIT_PROGRAM_FAILURE, argv[0]);


			}  //  if ( !isInt(optarg) )
			flags.pad = atoi(optarg);			
			break;
		case 'r':
			flags.remove = true;
			break;
		case 'i':
			flags.ignoreWarnings = true;
			break;
		case 'v':
			flags.verbose = true;
			break;
		default:
			e_usage(EXIT_USAGE, argv[0]);
			// printf("Unknown option: %c\n", currentFlag);
			break;


		}  //  switch ( currentFlag )


	}  //  while ( (currentFlag=getopt_long(argc, argv, "t:p:")) != -1 )


	// (void)flags;


	char** file = argv + optind;
	int nFiles = argc-optind;
	if ( !nFiles )
		e_usage(EXIT_USAGE, argv[0]);


	if ( !flags.ignoreWarnings && getConf() != 1 )


	{


		printf("Aborting...");


	}  //  if ( !flags.ignoreWarnings && getConf() != 1 )


	for ( int currentFile = 0; currentFile < nFiles; currentFile++ )


	{


		SHREDDERFILE ShredderFile;


		if ( checkIfFileExists(file[currentFile]) == -1 )


		{


			error(EXIT_FAILURE, errno, "%s", file[currentFile]);


		}  //  if ( checkIfFileExists(file[currentFile]) == -1 )



		else if ( OpenFile(file[currentFile], "r+", &ShredderFile) == -1 )


		{


			error(EXIT_FAILURE, errno, "Error while opening %s", file[currentFile]);


		}  //  else if ( OpenFile(file[currentFile], "r+", &ShredderFile) == -1 )


		else if ( ShredFile(&ShredderFile, flags) == -1 )


		{


			error(EXIT_FAILURE, errno, "Error while shredding %s", file[currentFile]);


		}  //  else if ( ShredFile(file[currentFile], "r+", &ShredderFile) == -1 )


		else if ( CloseFile(&ShredderFile) == -1 )


		{


			error(EXIT_FAILURE, errno, "Error while shredding %s", file[currentFile]);


		}  //  else if ( CloseFile(&ShredderFile) == -1 )



		if ( flags.remove && RemoveFile(&ShredderFile) != 0 )


		{


			error(EXIT_FAILURE, errno, "Error while removing file %s", file[currentFile]);


		}  //  if ( flags.remove )


	}  //  for ( int currentFile = 0; currentFile < nFiles; currentFile++ )


	return 0;


}  //  int main(int argc, char** argv)

