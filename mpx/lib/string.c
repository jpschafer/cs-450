#include <system.h>
#include <string.h>
#include <stdarg.h>
#include <core/serial.h>
#include "../modules/mpx_supt.h"

/* ****************************** *
 * ********* Your Task: ********* *
 * ******** complete the ******** *
 * * following string functions * *
 * ****************************** */

 /*
	Procedure..: isCharNumeric
	Description..: True if char is numeric, otherwise false.
	Params..: test-char to test
*/
int isCharNumeric(char test) {
	if (test >= '0' && test <= '9') {
		return 1;
	} else {
		return 0;
	}
}

int isStringNumeric(const char *str) {
    int i = 0;
    if (str[0] == '-') {
        i++;
    }

    for (; *str != '\0'; str++) {
        if (isCharNumeric(*str) == 0) {
            return 0;
        }
    }

    return 1;
}

/*
  Procedure..: strlen
  Description..: Returns the length of a string.
  Params..: str-input string
*/
int strlen(const char *str) {
	int charCount;
	for (charCount = 0; *str != '\0'; str++, charCount++);
	
  return charCount; // return length of string
}

/*
  Procedure..: strcpy
  Description..: Copy one string to another.
  Params..: dest-destination, src-source
*/
char* strcpy(char *dest, const char *src) {
	char *temp = dest;
	while (*src != '\0') {
		*dest++ = *src++;
	}
	
	return temp; // return pointer to destination string
}

/*
  Procedure..: atoi
  Description..: Convert an ASCII string to an integer
  Params..: const char *str -- String
*/
int atoi(const char *str) {
	if (*str == NULL) return 0;
	
	int value = 0;
	int sign = 1;
	int currentChar = 0;
	
	if (str[0] == '-') {
		sign = -1;
		currentChar++;
	}
	
	for (; str[currentChar] != '\0'; currentChar++) {
		if (!isCharNumeric(str[currentChar])) {
			return 0;
		} else {
			value = value*10 + (str[currentChar] - '0'); //The value of '0' is 48, making the ASCII value of str[currentChar] simply be the value of the number it represents
		}
	}
	
  return (value * sign); // return integer
}

/*
  Procedure..: strcmp
  Description..: String comparison
  Params..: str1-string 1, str2-string 2
*/
int strcmp(const char *str1, const char *str2) {
	unsigned char s1, s2;
	
	while (1) {
		s1 = *str1++;
		s2 = *str2++;
		if (s1 != s2) {
			return (s1 - s2);
		}
		if (s1 == '\0') break;
	}
	
	return 0;
}

/*
  Procedure..: reverse
  Description..: Reverses a string from front to back
  Params..: str-string to reverse
*/
void reverse(char *str) {
		int length = strlen(str);
    int start = 0;
    int end = length - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

/*
  Procedure..: itoa
  Description..: converts integer to string array
  Params..: value-number to covnert, str-destination for string
*/
char* itoa(int value, char* str) {
    int i = 0;
    int isNegative = 0;
    
    if (value == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return str;
    } else {
        if (value < 0) {
            isNegative = 1;
            value = -value;
        }
        
        while (value != 0) {
            int remainder = value % 10;
            str[i++] = remainder + '0';
            value = value/10;
        }
        
        if (isNegative) {
            str[i++] = '-';
        }
        
        str[i] = '\0';
        reverse(str);
        return str;
    }
}

/*
  Procedure..: sprintf
  Description..: Format a string
  Params..: str-destination for formatted string, format-instructions to format by, ...-variable(s) to be included in formatted string
*/
int sprintf (char *str, const char *format, ...) {
    va_list valist;
    va_start(valist, format);
    char letter;
    char numberAsArray[21];
    numberAsArray[0] = '\0';
    int index, number, strlength;
    for (index = 0; index < strlen(format); index++) {
    	strlength = strlen(str);
        if (format[index] == '%') {
        	if (format[++index] == '%') {
            	str[strlength] = '%';
            	str[strlength + 1] = '%';
        		str[strlength + 2] = '\0';
        	} else {
		        switch (format[index]) {
		            case 'c':
		                letter = va_arg(valist, int);
		                str[strlength] = letter;
		                str[strlength + 1] = '\0';
		                break;
		            case 's':
		                strcat(str, va_arg(valist, char*));
		                break;
		            case 'd':
		                number = va_arg(valist, int);
		                itoa(number, numberAsArray);
		                strcat(str, numberAsArray);
		                break;
		            default:
		                return 0;
		        }
		     }
        } else {
            str[strlength] = format[index];
            str[strlength + 1] = '\0';
        }
    }
    
    va_end(valist);
    return 1;
}

/*
  Procedure..: printf
  Description..: Formats and prints string
  Params..: format-instructions to format by, ...-variable(s) to be included in formatted string
*/
int printf(const char *format, ...) {
	char str[256]; //Initializes To Empty String, As Array wont deinitialize properly...
	va_list valist;
	va_start(valist, format);
	char letter;
    char numberAsArray[21];
    numberAsArray[0] = '\0';
    int index, number, strlength;
    for (index = 0; index < strlen(format); index++) {
		strlength = strlen(str);
        if (format[index] == '%') {
        	if (format[++index] == '%') {
            	str[strlength] = '%';
            	str[strlength + 1] = '%';
        		str[strlength + 2] = '\0';
        	} else {
        		switch (format[index]) {
                case 'c':
                    letter = va_arg(valist, int);
                    str[strlength] = letter;
                    str[strlength + 1] = '\0';
                    break;
                case 's':
                    strcat(str, va_arg(valist, char*));
                    break;
                case 'd':
                    number = va_arg(valist, int);
                    itoa(number, numberAsArray);
                    strcat(str, numberAsArray);
                    break;
                default:
                    return 0;
            	}
        }
        } else {
            str[strlength] = format[index];
            str[strlength + 1] = '\0';
        }
    }
    
    va_end(valist);
    serial_print(str);
	str[0] = '\0';
    return 1;
}


/* ---------------------------------------
    Functions below this point are given.
    No need to tamper with these!
   --------------------------------------- */

/*
  Procedure..: strcat
  Description..: Concatenate the contents of one string onto another.
  Params..: s1-destination, s2-source
*/
char* strcat(char *s1, const char *s2)
{
	char *rc = s1;
	if (*s1) while(*++s1);
 	while( (*s1++ = *s2++) );
	return rc;
}

/*
  Procedure..: isspace
  Description..: Determine if a character is whitespace.
  Params..: c-character to check
*/
int isspace(const char *c)
{
  if (*c == ' '  ||
      *c == '\n' ||
      *c == '\r' ||
      *c == '\f' ||
      *c == '\t' ||
      *c == '\v'){
    return 1;
  }
  return 0;
}

/*
  Procedure..: memset
  Description..: Set a region of memory.
  Params..: s-destination, c-byte to write, n-count
*/
void* memset(void *s, int c, size_t n)
{
  unsigned char *p = (unsigned char *) s;
  while(n--){
    *p++ = (unsigned char) c;
  }
  return s;
}

/*
  Procedure..: strtok
  Description..: Split string into tokens
  Params..: s1-string, s2-delimiter
*/
char* strtok(char *s1, const char *s2)
{
  static char *tok_tmp = NULL;
  const char *p = s2;

  //new string
  if (s1!=NULL){
    tok_tmp = s1;
  }
  //old string cont'd
  else {
    if (tok_tmp==NULL){
      return NULL;
    }
    s1 = tok_tmp;
  }

  //skip leading s2 characters
  while ( *p && *s1 ){
    if (*s1==*p){
      ++s1;
      p = s2;
      continue;
    }
    ++p;
  }

  //no more to parse
  if (!*s1){
    return (tok_tmp = NULL);
  }

  //skip non-s2 characters
  tok_tmp = s1;
  while (*tok_tmp){
    p = s2;
    while (*p){
      if (*tok_tmp==*p++){
	*tok_tmp++ = '\0';
	return s1;
      }
    }
    ++tok_tmp;
  }

  //end of string
  tok_tmp = NULL;
  return s1;
}
