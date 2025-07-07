#include <shredder.h>


uint32_t Random32BitNumber()


{


	// DEBUGLOGSTATUS("Generating random 32 bit number.\n");
	uint32_t randomNumber;
	getrandom(&randomNumber, sizeof(uint32_t), 0);
	return randomNumber;


}  //  uint32_t Random32BitNumber()


uint16_t Random16BitNumber()


{


	uint16_t randomNumber;
	randomNumber = Random32BitNumber()%0xFFFF;
	return randomNumber;


}  //  uint32_t Random16BitNumber()


int Random8BitNumber()


{


	int randomNumber;
	randomNumber = Random16BitNumber()%0xFF;
	return randomNumber;


}  //  int Random8BitNumber()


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

