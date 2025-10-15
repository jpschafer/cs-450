#include <time.h>

void gettime() {

    //Grab Registers
    unsigned char second = get_RTC_register(SECOND);
    unsigned char minute = get_RTC_register(MINUTE);
    unsigned char hour = get_RTC_register(HOUR);

    //Convert & Store
    os_clock.sec = BCD_to_int(second);
    os_clock.min = BCD_to_int(minute);
    os_clock.hour = BCD_to_int(hour);

    //Report Time to Console
    char snum[128] = {}; //Guarantees that String holder is cleared of garbage each time.
    sprintf(snum, "Current Time: %d:%d:%d", os_clock.hour, os_clock.min, os_clock.sec);
    serial_println(snum);
}

void getdate() {


    unsigned char day_of_week = get_RTC_register(DAY_OF_WEEK);
    unsigned char day_of_month = get_RTC_register(DAY_OF_MONTH);
    unsigned char month = get_RTC_register(MONTH);
    unsigned char year = get_RTC_register(YEAR);

    os_clock.day_w = BCD_to_int(day_of_week);
    os_clock.day_m = BCD_to_int(day_of_month);
    os_clock.mon = BCD_to_int(month);
    os_clock.year = get_full_year(BCD_to_int(year));

    //Calculate Day of Year from date
    os_clock.day_y = day_of_year(os_clock.mon, os_clock.day_m, os_clock.year);

    //Report Date to Console
    char snum[128] = {}; //Guarantees that String holder is cleared of garbage each time.
    sprintf(snum, "%d/%d/%d day of week:%d day of year:%d", os_clock.mon, os_clock.day_m, os_clock.year, os_clock.day_w, os_clock.day_y);
    serial_println(snum);
}

void settime(int h, int m, int s) {

    //Check Hour Bounds
    if (h > 23 || h < 0) {
        serial_println("ERROR: Cannot set time, hour is out of bounds 0-23");
        return;
    }

    //Check Minute Bounds
    if (m > 59 || m < 0) {
        serial_println("ERROR: Cannot set time, minute is out of bounds 0-59");
        return;
    }

    //Check Second Bounds
    if (s > 59 || s < 0) {
        serial_println("ERROR: Cannot set time, second is out of bounds 0-59");
        return;
    }

    //If bounds check out, go ahead and set registers
    set_RTC_register(HOUR, h);
    set_RTC_register(MINUTE, m);
    set_RTC_register(SECOND, s);
}

void setdate(int m, int d, int y) {

    //Check that day exists in month!
    int num_days = days[m-1];
    if (is_leap_year(m, d, get_full_year(y)) && m == 2) {
        num_days++; //Add Leap year to our bounds check if necessary
    }
    if (d > num_days || d < 1) {
        serial_println("ERROR: Cannot set date, day of month is outside of bounds");
        return;
    }

    //Check that Month exists
    if (m > 12 || y < 1) {
        serial_println("ERROR: Cannot set date, month outside of bounds 0-11");
    }
    //Check that 2 digit year exists
    if (y > 99 || y < 0) {
        serial_println("ERROR: Cannot set date, 2 digit year outside of bounds 00-99.");
        return;
    }

    //If bounds check out, set registers
    set_RTC_register(DAY_OF_MONTH, d);
    set_RTC_register(MONTH, m);
    set_RTC_register(YEAR, y); //Register only stores the two digits.

    unsigned char day_w = day_of_week(d, m, y); //Determine Day of Week
    set_RTC_register(DAY_OF_WEEK, day_w); //Set Day of Week
}

//Helper Functions
unsigned char get_RTC_register(int reg) {
    outb(RTC, reg);
    return inb(CMOS_DATA);
}

void set_RTC_register(int reg, int val) {
    sti(); //Stop Interrupts
    outb(RTC, reg);//Set Register
    outb(CMOS_DATA, int_to_BCD(val)); //Set Register's Value
    cli();//Re-Enable interrupts
}

int BCD_to_int(unsigned char val) {
    int conv = ((val & 0xF0) >> 4) * 10 + (val & 0x0F);
    return conv;
}

unsigned char int_to_BCD(int val) {
    unsigned char conv = ((val / 10) << 4) | (val % 10);
    return conv;
}

int day_of_week(int m, int d, int y) {
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    y -= m < 3;
    return (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7;
}

int is_leap_year(int m, int d, int y) {
    if (((y % 4 == 0) && (y % 100 != 0)) || (y % 400 == 0)) {
        if (m > 1 || (m == 1 && d == 29)) {
            return 1;
        }
    }
    return 0;
}

int day_of_year(int m, int d, int y) {

    int sum = 0;
    int i = 0;
    for(i = 1; i < m; i++) {
        sum = sum + days[i-1];
    }
    int day_y = sum + d;

    //Add Leap Year if necessary
    day_y = day_y + is_leap_year(m, d, y);

    return day_y;
}

int get_full_year(int y) {
    y += (CURRENT_YEAR / 100) * 100;
    if(y < CURRENT_YEAR) {
        y += 100;
    }
    return y;
}

