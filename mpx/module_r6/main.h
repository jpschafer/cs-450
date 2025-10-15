#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

#define ERROR_FEW_ARGS ANSI_COLOR_RED "**ERROR: MUST SUPPLY ARGUMENT FOR FILENAME OF IMAGE**\n" ANSI_COLOR_RESET
#define ERROR_MANY_ARGS ANSI_COLOR_RED "**ERROR: TOO MANY ARGUMENTS, SUPPLY ONLY ARGUMENT FOR IMAGE**\n" ANSI_COLOR_RESET
#define ERROR_FILE_NOT_FOUND ANSI_COLOR_RED "**ERROR: IMAGE FILE NOT FOUND**\n" ANSI_COLOR_RESET
#define ERROR_INVALID_INPUT ANSI_COLOR_RED "**ERROR: INVALID USER INPUT**\n" ANSI_COLOR_RESET
#define ERROR_ALREADY_ROOT ANSI_COLOR_RED "**ERROR: YOU ARE ALREADY AT ROOT!**\n" ANSI_COLOR_RESET
#define ERROR_DIR_NOT_EXIST ANSI_COLOR_RED "**ERROR: DIRECTORY DOESN'T EXIST!**\n" ANSI_COLOR_RESET

#define CLOSING_IMAGE "Closing Image...."
#define IMAGE_CLOSED "Image is Now Closed"
#define SHUTTING_DOWN "File System Reader is now Shutting Down..."

#define BOOT_SECTOR_CLUSTER 0
#define ROOT_DIR_CLUSTER 19
#define SECTOR_SIZE 512
#define DIR_SIZE 32
#define MAX_DIR 16
#define YEAR_OFFSET 1980

//Startup Prototypes
void load_boot();
void load_root();
void load_fat_table();
unsigned int get_fat_entry();

//Command Handler Prototypes
void commhand();
void print_boot();
void print_root();
void cd(char* arg);
void print_dir(char* arg);
void type(char* arg);
void help(char* arg);

//File & Helper Prototypes
void load_dir();
void trim(char* s);
char* format_date(unsigned int date);
char* format_time(unsigned int time);

char file_path[256] = "/";
FILE *img;

/* Boot Sector Variables */
typedef struct boot {
	unsigned int bps;
	unsigned int spc;
	unsigned int res_sec;
	unsigned int fat_copy;
	unsigned int root_dirs;
	unsigned int tot_sec_f12;
	unsigned int spf;
	unsigned int spt;
	unsigned int heads;
	unsigned int total_sec;
	unsigned int boot_sig;
	unsigned int volume_id;
	char volume_label[12]; //11 Characters, 1 End Char
	char fst[9]; // 8 Chars, 1 End Char
} boot;
boot img_boot;

/* Directory Variables & Structure */
typedef struct dir {
	char name[9];
	char ext[5];
	char attr;
	unsigned int res;
	unsigned int c_time;
	unsigned int c_date;
	unsigned int la_date;
	unsigned int lw_time;
	unsigned int lw_date;
	unsigned int fl_cluster;
	unsigned int size;
	unsigned int seek; //Stores Numeric Location of Directory Entry
	unsigned int parent_dir;
} dir;
dir root_dir;
dir curr_dir;


typedef struct dir_list {
	dir dir[16]; //Array of Directories
	int num; //Number of Directories Used
} dir_list;

dir_list curr_list;
char* curr_path; 
int fat[3072];