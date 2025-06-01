#include <shredder.h>


//  This is not meant to be cryptographically secure as per FIPS standards
uint32_t Random32BitNumber()


{


	// DEBUGLOGSTATUS("Generating random 32 bit number.\n");
	uint32_t randomNumber;
	srand(__rdtsc());
	int rand1 = rand();
	int rand2 = rand();
	// int rand3 = rand();
	// int rand4 = rand();
	randomNumber = rand1 | (rand2 >> 8);
	// DEBUGLOGSTATUS("Random number 1: %d Random number 2: %d\n", rand1, rand2);
	// DEBUGLOGGOOD("Generated random number: 0x%.2X\n", randomNumber);
	return randomNumber;


}  //  uint32_t Random32BitNumber()


uint16_t Random16BitNumber()


{


	uint32_t randomNumber;
	randomNumber = Random32BitNumber()%0xFFFF;
	return randomNumber;


}  //  uint32_t Random16BitNumber()


int Random8BitNumber()


{


	uint16_t randomNumber;
	randomNumber = Random16BitNumber()%0xFF;
	return (int)randomNumber;


}  //  uint32_t Random16BitNumber()


unsigned char *randomBytes(unsigned char *buf, int length)


{


	int counter = 0;
	DEBUGLOGSTATUS("Generating a %d byte buffer.\n", length);
	while ( counter < length )


	{


		// DEBUGLOGSTATUS("Generating number %d.\n", counter + 1);
		*buf = Random8BitNumber();
		counter++;
		buf++;


	}  //  while ( counter < length )


	buf-=counter;
	DEBUGLOGGOOD("Generated a %d byte buffer.\n", length);
	return buf;


}  //  unsigned char *randomBytes(unsigned char *buf, int length)

