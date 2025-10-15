#include <main.h>

int main( int argc, char *argv[] ) {

	/* Handle User Image Arguments */
	if( argc == 2 ) {
		printf("The file name supplied is %s\n", argv[1]);
	}
	else if( argc > 2 ) {
		printf(ERROR_MANY_ARGS);
		return 0;
	}
	else {
		printf(ERROR_FEW_ARGS);
		return 0;
	}
	/* Open Image for both reading and writing */
	printf("Creating File Pointer...");
	img = fopen(argv[1], "r");
	if (img == NULL) {
		printf("File Doesn't Exist! \n");
		return 0;
	} else {
		printf("Pointer Created\n");
	}
	
	/* Load Boot Sector */
	printf("Loading Boot Sector...");
	load_boot();
	printf("Boot Sector Loaded\n");
	/* Load Root Directory */
	printf("Loading Root Directory...");
	load_root();
	
	printf("Root Directory Loaded\n");
	
	printf("Loading FAT Table...");
	load_fat_table();
	
	printf("Fat Table Loaded\n");
	
	/* Execute Command Handler Function */
	printf("Handing Execution over to Command Handler...");
	commhand();
	
	/* When Commhand Returns, Close Image */
	printf(CLOSING_IMAGE);
	fclose(img);
	printf(IMAGE_CLOSED);
	printf(SHUTTING_DOWN);
	return(0);
}

/*
	commhand
	Handles all command input and prints a bash like interface
*/
void commhand() {
	int quit = 0;
	int valid = 0;
	
	/* Welcome User */
	printf("Done\n\n");
	printf("Welcome to NA's File System Reader! :)\n");
	printf("This reader has been designed to behave/look like Linux Bash!\n");
	printf("If you need help, simply type the command 'help <command_name>'\n");
	printf("'help help' will provide you a list of commands as well! Have fun!\n");
	
	while(!quit) {
		char line[256] = "";
		char command[64] = "";
		char arg1[128] = "";
		char arg2[64] = "";
		
		/* Safe Scan Input */
		printf("%s$ ", file_path);
		if (fgets(line, sizeof(line), stdin)) {
			int sNum = sscanf(line, "%s %s %s", command, arg1, arg2);
			//printf("%d", sNum);
			if (3 >= sNum || sNum > 0 ) {
				valid = 1;
			} else {
				valid = 0;
			}
		}
		
		/* Handle User Input */
		if (valid) {
			if(strcmp(command, "printBoot") == 0) {
				print_boot();
			} else if(strcmp(command, "printRoot") == 0) {
				print_root();
			} else if (strcmp(command, "cd") == 0) {
				cd(arg1);
			} else if (strcmp(command, "ls") == 0) {
				print_dir(arg1);
			} else if (strcmp(command, "type") == 0) {
				type(arg1);
			} else if (strcmp(command, "help") == 0) {
				help(arg1);
			} else {
				printf(ERROR_INVALID_INPUT);
			}
		} else {
			printf(ERROR_INVALID_INPUT);
		}
	}
}

/*
	load_boot
	Loads Contents of Boot Sector into proper C Types by using Bitwise Magic.
	Later Bytes are shifted the most as this data is stored in little endian.
*/

void load_boot() {
	unsigned char buffer[SECTOR_SIZE]; //Sector Buffer, Unsigned to prevent problems
	fseek(img, BOOT_SECTOR_CLUSTER, SEEK_SET);
  	fread(buffer, 1, SECTOR_SIZE, img);
	
	img_boot.bps = (buffer[12] << 8 | buffer[11]); //Bytes per Sector
	img_boot.spc =  (0 << 8 | buffer[13]); //Sectors Per Cluster
 	img_boot.res_sec = (buffer[15] << 8 | buffer[14]); //Number of Reserved Sectors
  	img_boot.fat_copy = (0 << 8 | buffer[16]); //Number of FAT Copies
 	img_boot.root_dirs = ((buffer[18] << 8) | buffer[17]); //Max Number of Root Directory Entries
 	img_boot.total_sec = (buffer[20] << 8 | buffer[19]); //Total number of Sectors in the File System
  	img_boot.spf = (buffer[23] << 8 | buffer[22]); //Number of Sector per FAT
 	img_boot.spt = (buffer[25] << 8 | buffer[24]); //Sectors per Track
  	img_boot.heads = (buffer[27] << 8 | buffer[26]);//Number of Heads
  	img_boot.tot_sec_f12 = (buffer[35] << 24 |  buffer[34] << 16 | buffer[33] << 8 | buffer[32]); //Total Sector Count for FAT12
 	img_boot.boot_sig = buffer[38]; //Boot Signature
  	img_boot.volume_id = ((buffer[42] << 24  | buffer[41]) << 16  | (buffer[40] << 8 | buffer[39])); //Volume ID
  	
	strncpy(img_boot.volume_label, &buffer[43], 11);
	strncpy(img_boot.fst, &buffer[54], 8);
}

/*
	load_root
	Loads Root Directory. 
*/
void load_root() {
	
	/* Load Directory into Buffer */
	unsigned char buffer[DIR_SIZE]; //Sector Buffer
	int offset = ROOT_DIR_CLUSTER*img_boot.spc*img_boot.bps;
	fseek(img, offset, SEEK_SET);
	fread(buffer, 1, DIR_SIZE, img);
	
	/* Copy Raw Values Into fields */
	strncpy(root_dir.name, &buffer[0], 8); //File Name
	strncpy(root_dir.ext, &buffer[8], 4); //Extension
	root_dir.attr = buffer[11];
	root_dir.res = (buffer[13] << 8 | buffer[12]); //Number of Reserved Sectors
  	root_dir.c_time = (buffer[15] << 8 | buffer[14]); // Creation Time
	root_dir.c_date = (buffer[17] << 8 | buffer[16]); // Creation Date
	root_dir.la_date = (buffer[19] << 8 | buffer[17]); // Last Access Date
	root_dir.lw_time = (buffer[23] << 8 | buffer[22]); // Last Write Time
	root_dir.lw_date = (buffer[25] << 8 | buffer[24]); // Last Write Date
	root_dir.fl_cluster = (buffer[27] << 8 | buffer[26]); // First Logical Cluster
	root_dir.size = (buffer[31] << 24 |  buffer[30] << 16 | buffer[29] << 8 | buffer[28]); //File Size
	root_dir.seek = offset;
	root_dir.parent_dir = 19;
	/* Trim Trailing whitespace on directory name */
	trim(root_dir.name);
	trim(root_dir.ext);
	
	
	/* Copy Raw Values Into fields */
	strncpy(curr_dir.name, &buffer[0], 8); //File Name
	strncpy(curr_dir.ext, &buffer[8], 4); //Extension
	curr_dir.attr = buffer[11];
	curr_dir.res = (buffer[13] << 8 | buffer[12]); //Number of Reserved Sectors
	curr_dir.c_time = (buffer[15] << 8 | buffer[14]); // Creation Time
	curr_dir.c_date = (buffer[17] << 8 | buffer[16]); // Creation Date
	curr_dir.la_date = (buffer[19] << 8 | buffer[17]); // Last Access Date
	curr_dir.lw_time = (buffer[23] << 8 | buffer[22]); // Last Write Time
	curr_dir.lw_date = (buffer[25] << 8 | buffer[24]); // Last Write Date
	curr_dir.fl_cluster = (buffer[27] << 8 | buffer[26]); // First Logical Cluster
	curr_dir.size = (buffer[31] << 24 |  buffer[30] << 16 | buffer[29] << 8 | buffer[28]); //File Size
	curr_dir.seek = offset;
	curr_dir.parent_dir = 19;
	/* Trim Trailing whitespace on directory name */
	trim(curr_dir.name);
	trim(curr_dir.ext);
	
	/* Load Root Directory's Listing */
	load_dir();	
	
	//Set Filepath String to Root
	sprintf(file_path, "%s%s%s:%s/%s", ANSI_COLOR_GREEN, root_dir.name, ANSI_COLOR_RESET, ANSI_COLOR_MAGENTA, ANSI_COLOR_RESET);
}
/*
	
*/
void help(char *response){
if(strcmp(response,"printRoot")==0) {
		printf("Shows the following information about the Root Sector:\n"
				"Root Directory Info\n"
				"Directory Name\n"
				"Extension\n"
				"Root Directory Attributes\n"
				"Reserved\n"
				"Creation Time\n"
				"Creation Date\n"
				"Last Access Date\n"
				"Last Write Time\n"
				"Last Write Date\n"
				"First Logical Cluster\n"
				"File Size\n"		
				"File List\n");
	} else if(strcmp(response,"printBoot")==0) {
		printf("Shows the following information about the Boot Sector:\n"
				"Bytes Per Sector\n"
				"Sectors Per Cluster\n"
				"Number of reserved Sectors\n"
				"Number of FAT Copies:\n"
				"Max Number of Root Dir Entries\n"
				"Total # of Sectors in File System\n"
				"Number of Sectors Per FAT\n"
				"Sectors Per Track\n"
				"Number of Heads\n"
				"Total Sector Count for FAT32\n"
				"Boot Signature\n"
				"Volume ID\n"		
				"Volume Label\n"
				"File System Type\n");
	} else if(strcmp(response,"ls")==0) {
		printf("List Directory: By default prints the entire current directory. User can also specify a file name or file type and list only the information for those files. EX:“list README.BAT” or “list *.txt”\n");
	} else if(strcmp(response,"type")==0) {
		printf("This command will print the contents of any file with the following extensions: \n.TXT \n.BAT \n.C\n");
	} else if(strcmp(response,"rename")==0) {
		printf("This command will allow the user to rename a file or directory. Names in FAT12 are at least 8 characters with a 3 Character extention\n");
	} else if(strcmp(response,"cd")==0) {
		printf("Changes the current directory to the one specified\n");
	} else if(strcmp(response,"help")==0) {
		printf("Help followed by one of the following commands tells you what it does:\n printRoot \n printBoot \n ls \n type \n rename \n cd \n help \n ");
		
	} else{ 
		printf("Type a command after help to see what it does. If you need a list of commands, type \'help help\'\n");
	}
}
/*
	print_boot
	Prints boot sector info of image from boot Structure.
*/
void print_boot() {
	printf("Boot Sector Info: \n");	
	printf("Bytes Per Sector: %d\n", img_boot.bps);
	printf("Sectors Per Cluster: %d\n", img_boot.spc);
	printf("Number of Reserved Sectors: %d\n", img_boot.res_sec);
	printf("Number of FAT Copies: %d\n", img_boot.fat_copy);
	printf("Max Number of Root Dir Entries: %d\n", img_boot.root_dirs);
	printf("Total # of Sectors in File System: %d\n", img_boot.tot_sec_f12);
	printf("NUmber of Sectors Per FAT: %d\n", img_boot.spf);
	printf("Sectors Per Track: %d\n", img_boot.spt);
	printf("Number of Heads: %d\n", img_boot.heads);
	printf("Total Sector Count for FAT32: %d\n", img_boot.total_sec);
	printf("Boot Signature: %d\n", img_boot.boot_sig);
	printf("Volume ID: %d\n", img_boot.volume_id);
	printf("Volume Label: %s\n", img_boot.volume_label);
	printf("File System Type: %s\n", img_boot.fst);
}

/*
	print_root
	Prints Root Directory Information from Directory Structure.
*/
void print_root() {
	printf("Root Directory Info: \n");	
	printf("Directory Name: %s\n", root_dir.name);
	printf("Extension: %s\n", root_dir.ext);
	printf("Root Dir Attribute Number: %d\n", root_dir.attr); //To Fix...
	printf("Reserved: %d\n", root_dir.res);
	printf("Creation Time: %s\n", format_time(root_dir.c_time));
	printf("Creation Date: %s\n", format_date(root_dir.c_date));
	printf("Last Access Date: %s\n", format_date(root_dir.la_date));
	printf("Last Write Time: %s\n", format_time(root_dir.lw_time));
	printf("Last Write Date: %s\n", format_date(root_dir.lw_date));
	printf("First Logical Cluster: %d\n", root_dir.fl_cluster);
	printf("File Size (Bytes): %d\n", root_dir.size);
	printf("File List: \n");
	
	for (int i = 0; i < curr_list.num; i++) {
		if (curr_list.dir[i].name != NULL) {
			printf("%s.%s\n", curr_list.dir[i].name, curr_list.dir[i].ext);
		}
	}
}

void cd(char* path) {
	
	if (*path == EOF || *path == '\0') { //No Arg
		printf(ERROR_INVALID_INPUT);
	} else if (strcmp(path, "..") == 0) {
		if (curr_dir.fl_cluster == root_dir.fl_cluster) {
			printf(ERROR_ALREADY_ROOT);
		} else {
			//strcpy(file_path, strstr(file_path, strcat("\\", curr_dir.name))); //TODO: Update file_path to use your fucking coloring hippy dippy shit, look into strstr() and how I'm currently using it, might be helpful
			
			/* Load Directory into Buffer */
			unsigned char buffer[DIR_SIZE]; //Sector Buffer
			int offset = (curr_dir.parent_dir+31)*img_boot.spc*img_boot.bps;
			printf("%d\n", offset);
			fseek(img, offset, SEEK_SET);
			fread(buffer, 1, DIR_SIZE, img);
	
			/* Copy Raw Values Into fields */
			strncpy(curr_dir.name, &buffer[0], 8); //File Name
			strncpy(curr_dir.ext, &buffer[8], 4); //Extension
			curr_dir.attr = buffer[11];
			curr_dir.res = (buffer[13] << 8 | buffer[12]); //Number of Reserved Sectors
  			curr_dir.c_time = (buffer[15] << 8 | buffer[14]); // Creation Time
			curr_dir.c_date = (buffer[17] << 8 | buffer[16]); // Creation Date
			curr_dir.la_date = (buffer[19] << 8 | buffer[17]); // Last Access Date
			curr_dir.lw_time = (buffer[23] << 8 | buffer[22]); // Last Write Time
			curr_dir.lw_date = (buffer[25] << 8 | buffer[24]); // Last Write Date
			curr_dir.fl_cluster = (buffer[27] << 8 | buffer[26]); // First Logical Cluster
			curr_dir.size = (buffer[31] << 24 |  buffer[30] << 16 | buffer[29] << 8 | buffer[28]); //File Size
			curr_dir.parent_dir = curr_dir.seek;
			curr_dir.seek = offset;
			/* Trim Trailing whitespace on directory name */
			trim(curr_dir.name);
			trim(curr_dir.ext);
			
			load_dir();
		}
	} else {
		int i;
		dir* new_dir;
		for (i = 0; i < curr_list.num; i++) {
			if (strcmp(curr_list.dir[i].name, path) == 0) {
				new_dir = &curr_list.dir[i];
				break;
			}
		}
		
		if (new_dir == NULL) {
			printf(ERROR_DIR_NOT_EXIST);
		} else {
			/* Load Directory into Buffer */
			unsigned char buffer[DIR_SIZE]; //Sector Buffer
			int offset = (new_dir->fl_cluster+31)*img_boot.spc*img_boot.bps;
			fseek(img, offset, SEEK_SET);
			fread(buffer, 1, DIR_SIZE, img);
	
			/* Copy Raw Values Into fields */
			strncpy(curr_dir.name, &buffer[0], 8); //File Name
			strncpy(curr_dir.ext, &buffer[8], 4); //Extension
			curr_dir.attr = buffer[11];
			curr_dir.res = (buffer[13] << 8 | buffer[12]); //Number of Reserved Sectors
  			curr_dir.c_time = (buffer[15] << 8 | buffer[14]); // Creation Time
			curr_dir.c_date = (buffer[17] << 8 | buffer[16]); // Creation Date
			curr_dir.la_date = (buffer[19] << 8 | buffer[17]); // Last Access Date
			curr_dir.lw_time = (buffer[23] << 8 | buffer[22]); // Last Write Time
			curr_dir.lw_date = (buffer[25] << 8 | buffer[24]); // Last Write Date
			curr_dir.fl_cluster = (buffer[27] << 8 | buffer[26]); // First Logical Cluster
			curr_dir.size = (buffer[31] << 24 |  buffer[30] << 16 | buffer[29] << 8 | buffer[28]); //File Size
			curr_dir.parent_dir = curr_dir.seek;
			curr_dir.seek = offset;
			/* Trim Trailing whitespace on directory name */
			trim(curr_dir.name);
			trim(curr_dir.ext);
			
			load_dir();
		}
	}
	//sprintf(file_path, "%s%s%s:%s/%s", ANSI_COLOR_GREEN, root_dir.name, ANSI_COLOR_RESET, ANSI_COLOR_MAGENTA, ANSI_COLOR_RESET);
}

/*
	load_dir
	Loads current directory's listing into an array of directories.
*/
void load_dir() {
	
	curr_list.num = 0; //Resets Curr List Numbers
	
	memset(&curr_list, 0, sizeof(curr_list));
	for(int i = 0; i < MAX_DIR; i++) {
		/* Load Directory into Buffer */
		char buffer[DIR_SIZE]; //Sector Buffer
		int offset = curr_dir.seek+i*DIR_SIZE;
		fseek(img, offset, SEEK_SET);
		fread(buffer, 1, DIR_SIZE, img);
		
		/* Break Loop if We Have No More Dir's */
		if (buffer[0] == 0x00) {
			break;
		}
		
		/* If First Character is Sigma, Skip */
		/* Load Directory Information */
		strncpy(curr_list.dir[i].name, &buffer[0], 8); //File Name
		strncpy(curr_list.dir[i].ext, &buffer[8], 4); //Extension
		curr_list.dir[i].attr = buffer[11];
		curr_list.dir[i].res = (buffer[13] << 8 | buffer[12]); //Number of Reserved Sectors
		curr_list.dir[i].c_time = (buffer[15] << 8 | buffer[14]); // Creation Time
		curr_list.dir[i].c_date = (buffer[17] << 8 | buffer[16]); // Creation Date
		curr_list.dir[i].la_date = (buffer[19] << 8 | buffer[17]); // Last Access Date
		curr_list.dir[i].lw_time = (buffer[23] << 8 | buffer[22]); // Last Write Time
		curr_list.dir[i].lw_date = (buffer[25] << 8 | buffer[24]); // Last Write Date
		curr_list.dir[i].fl_cluster = (buffer[27] << 8 | buffer[26]); // First Logical Cluster
		curr_list.dir[i].size = (buffer[31] << 24 |  buffer[30] << 16 | buffer[29] << 8 | buffer[28]); //File Size
		curr_list.dir[i].seek = offset;
		curr_list.dir[i].parent_dir = curr_dir.fl_cluster; //Parent Directory
		curr_list.num++; //Increment Number of Directories in curr List
		/* Trim Trailing whitespace on directory name */
		trim(curr_list.dir[i].name);
		trim(curr_list.dir[i].ext);
	}
}



void type(char* path) {
	if (*path == EOF || *path == '\0') { //No Arg
		printf(ERROR_INVALID_INPUT);
		return;
	}
	for(int i =0; i < curr_list.num; i++) {
		if (strstr(curr_list.dir[i].ext, path) != NULL) {
			if (strstr(curr_list.dir[i].name, path) != NULL) {
				printf("File found");
				char* buffer[512];
				int current_cluster = curr_list.dir[i].fl_cluster;
				int seek = (current_cluster+31)*(img_boot.spc*img_boot.bps);
				while(current_cluster != 0xFFF && getchar() != 'q'){
					fseek(img, seek, SEEK_SET);
					fread(&buffer, 1, 512, img);
					printf("%s\n", *buffer);
					printf("\nPress \x1b[32mAny Key\x1b[0m followed by \x1b[32mEnter\x1b[0m to continue... '\x1b[31mQ\x1b[0m' to quit.\n");
					current_cluster = fat[current_cluster];
					seek = (current_cluster+31)*(img_boot.spc*img_boot.bps);
				}
				break;
			}
		}
	}
	printf(ERROR_DIR_NOT_EXIST);
}

/*
	print_dir
	Prints the contents of the current directory, specific file, or subset
	of files.
*/
void print_dir(char* arg) {
	char fname[9] = "";
	char ext[4] = "";
	sscanf(arg, "%[^.].%s", fname, ext);
	printf("%s, %s\n", fname, ext);
	for (int i = 0; i < curr_list.num; i++) {
		if (curr_list.dir[i].name != NULL) {
			
			int canPrint = 0;
			if (arg[0] == EOF || arg[0] == '\0') { //No Arg
				canPrint = 1;
			} else if (strcmp(fname, "*") == 0) { //Wild Card
				if (strstr(curr_list.dir[i].ext, ext) != NULL) {
					canPrint = 1;
				}
			} else if (strstr(curr_list.dir[i].name, fname) != NULL) {
				if (strstr(curr_list.dir[i].ext, ext) != NULL) {
					canPrint = 1;
				}
			}
			
			if (entries[i].filename[0] == 0xE5 || entries[i].attributes & (HIDDEN | VOLUME_LABEL)) {
    			continue;
			}
			
			if (canPrint) {	   
				printf("%-10s %-10s ", format_date(curr_list.dir[i].c_date), format_time(curr_list.dir[i].c_time));
				if (0x10 & curr_list.dir[i].attr) {
					printf("%-10s <DIR> ", curr_list.dir[i].name);
				} else if (i == 0) {
					printf(".");
				} else {
					printf("%s.%s", curr_list.dir[i].name, curr_list.dir[i].ext);
				}
				printf("\n");
			}
		}
	}
}

/*
	trim
	Trims String given of trailing whitespace by setting end Char at 1st
	white space. Is safe terminating if given a real string pointer with
	no whitespaces.
*/
void trim(char* s) {
	
	int i = 0;
	while(!isspace(*s) && *s != '\0') {
		i++;
		*s++;
	}
	*s = '\0'; //End at Whitespaces or Reassigns in case there is no Whitespace.
}

void load_fat_table(){
	for (int i = 0; i < 3072; i++) {
		fat[i] = get_fat_entry(i);
	}
}

	
unsigned int get_fat_entry(int entry_num){
	int seek = 512;
	unsigned int entry;
	unsigned char buffer[2];
	seek += (3*entry_num)/2;

	fseek(img, seek, SEEK_SET);
	fread(&buffer, 1, 2, img);
	if(entry_num%2 == 0){
		entry = ((buffer[1] & 0x0F) << 8 | buffer[0]);
	} else {
		entry = (buffer[1] << 4 | (buffer[0] & 0xF0) >> 4);
	}
	return entry;
}

/*
	format_date
	Receives a Date Integer and converts it to a proper string
	date_buffer is predefined and static for the sake of not dealing with dynamic memory
	and possible problems with that as it would be painful to garbage collect.
	Probably wouldn't do it this way if there was a possibility of concurrent calls
	but since this program is single threaded I doubt it matters.
*/
char* format_date(unsigned int date) {
	static char date_buffer[32];
	unsigned int day = date 	& 0b0000000000011111;
	unsigned int month = date 	& 0b0000000111100000 >> 5;
	unsigned int year =  date 	& 0b1111111000000000 >> 9;
	
	sprintf(date_buffer, "%u/%u/%u", month, day, year + YEAR_OFFSET);
	return date_buffer;
}

/*
	format_time
	Receives a Time and formats it to a proper readable string
*/
char* format_time(unsigned int time) {
	static char time_buffer[32];
	unsigned int second = time 	& 0b0000000000011111;
	unsigned int minute = time 	& 0b0000011111100000 >> 5;
	unsigned int hour =  time 	& 0b1111100000000000 >> 9;
	
	sprintf(time_buffer, "%u:%u:%u", hour, minute, second*2);
	return time_buffer;
}
