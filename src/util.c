#include <shredder.h>


bool isInt(char* str)


{


	char c;
	while ( ( c=*str ) != 0 )


	{


		if ( ( c < '0' ) || ( c > '9' ) )
			return false;
		str++;


	}  //  while ( ( c=*str ) != 0 )


	return true;


}  //  bool isInt(char* str)


// int toInt(char *str)


// {


// 	int c;
// 	int ret = 0;
// 	int n = 1;
// 	if ( !isInt(str) )
// 		return -1;
	

// 	while ( ( c=*str ) != 0 )


// 	{


// 		ret+=(c-0x30)*pow(10, n);
// 		n++;
// 		str++;


// 	}  //  while ( ( c=*str ) != 0 )


// 	return ret;


// }  //  int toInt(char *str)

