#ifndef _TIME_H
#define _TIME_H

#include <core/io.h>
#include <string.h>
#include <system.h>
#include <core/serial.h>

#define CURRENT_YEAR 2017

//Definitions for Bank indexes
#define SECOND 0x00
#define SECOND_ALARM 0x01
#define MINUTE 0x02
#define MINUTE_ALARM 0x03
#define HOUR 0x04
#define HOUR_ALARM 0x05
#define DAY_OF_WEEK 0x06
#define DAY_OF_MONTH 0x07
#define MONTH 0x08
#define YEAR 0x09
#define RTC 0x70
#define CMOS_DATA 0x71

date_time os_clock; //Structure storing OS time

static int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; //Specifies Days of Each Month.

/**
 * gettime
 * Retrieves the time from the RTC Registers.
 */
void gettime();

/**
 * getdate
 * Retrieves the Date from the RTC Registers.
 */
void getdate();

/**
 * settime
 * Sets the time of the RTC register to the integers given.
 * @param h Hours(24-Hour Format)
 * @param m Minutes
 * @param s Seconds
 */
void settime(int h, int m, int s);

/**
 * setdate
 * Set's the date of time based on the 2 digit day, month, and year given.
 * @param d Day of Month
 * @param m Month
 * @param y Year of Century (ie. 17 for 2017)
 */
void setdate(int d, int m, int y);

/**
 * get_RTC_register
 * Obtains the Requested Real-Time-Clock Register's value
 * and returns the BCD value as an integer (binary).
 * @param reg Register to retrieve
 * @return int Register value
 */
unsigned char get_RTC_register(int reg);

/**
 * set_RTC_register
 *
 * @param reg The RTC Register we Want to Set (See Bank Definitions)
 * @param val Integer Value we Want to set the Register To (Will Convert to BCD)
 */
void set_RTC_register(int reg, int val);

/**
 * BCD_to_int
 * Converts a Binary Coded Decimal "unsigned char" to Binary "int"1
 * @param val BCD byte to convert
 * @return int C based integer
 */
int BCD_to_int(unsigned char val);

/**
 * Converts a C-based integer from binary to a byte (Or unsigned char) encoded in BCD.
 * @param val Integer we want to convert to BCD
 * @return unsigned char Binary Coded Decimal byte
 */
unsigned char int_to_BCD(int val);

/**
 * Retrieves the "Day of the year" based on the MM/DD/YY date.
 * @param m Month
 * @param d Day of Month
 * @param y 4-Digit Year
 * @return int Day of Year
 */
int day_of_year(int m, int d, int y);

/**
 * Determines the "Day of the week" based on the MM/DD/YY date.
 * @param m Month
 * @param d Day of Month
 * @param y 4-Digit Year
 * @return int Day of Month
 */
int day_of_week(int m, int d, int y);

/**
 * Determines Century of Year based on Software development date (ie. 2017)
 * If the Year is less than 2017 it is presumed that the year must be a century later
 * (ie. 16 -> 2116). This is returned as an integer in the format of YYYY.
 * @param y The 2 digit year
 * @return int Full 4 digit year
 */
int get_full_year(int y);

/**
 * Determines whether the given date would be a leap year.
 * @param m Month
 * @param d Day of Month
 * @param y 4-Digit Year
 * @return int 0 or 1 based on if it is a leap year, useful for Addition
 */
int is_leap_year(int m, int d, int y);

#endif
