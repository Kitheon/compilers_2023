/*
* Daniel Nash (nas8662@pennwest.edu), Kevin Reisch (rei3819@pennwest.edu), Dave Guest (gue4713@pennwest.edu)
* Group 3
* CSC 460 - Language Translations
* Compiler - Parser, Assignment 3
*/

#include "file_util.h"

/*
* Description:
*               Opens the file(s) passed to it
* Parameters:
*               numFiles which is the size of the array
*               fileNames char array which is
* Returns:
*               status as an integer: 0--> terminate, 1-->successful open
* Notes:
*/
int fileOpen(int numFiles, char *fileNames[]) {
	int status = 1;
	
	//store file path for later
	strcpy(file_path_str, fileNames[0]);

	switch(numFiles) {
		//case where no files are provided
		case 1:
			//get the input file
			printf("Please enter the name of the input file: ");
			gets(inputFileName);
			status = validateInput();

			//get the output file
			if(status == 1) {
				printf("Please enter the name of the output file: ");
				gets(outputFileName);
				while(!strcmp(outputFileName, inputFileName))
				{
					printf("Input File cannot be the same as the Output File. Enter a new Output File name: ");
					gets(outputFileName);
				}
				if(!strcmp(outputFileName, "")) {
					//null, set to inputFileName without the extension
					strcpy(outputFileName, removeExtension(inputFileName));
				}
				status = validateOutput();
			}
			break;

		//case where just the input file was provided
		case 2:
			//validate the input file
			strcpy(inputFileName, fileNames[1]);
			status = validateInput();

			//get the output file
			if(status == 1) {
				printf("Please enter the name of the output file: ");
				gets(outputFileName);

				while(!strcmp(outputFileName, inputFileName))
				{
					printf("Input File cannot be the same as the Output File. Enter a new Output File name: ");
					gets(outputFileName);
				}
				if (strcmp(outputFileName, "") == 0) {
					//null, set to inputFileName without the extension
					strcpy(outputFileName, removeExtension(inputFileName));
				}

				status = validateOutput();
			}
			break;

		//case where both the input file and the output file were provided
		case 3:
			//validate files
			strcpy(inputFileName, fileNames[1]);
			status = validateInput();
			
			if(status == 1) {
				strcpy(outputFileName, fileNames[2]);
				while(!strcmp(outputFileName, inputFileName))
				{
					printf("Input File cannot be the same as the Output File. Enter a new Output File name: ");
					gets(outputFileName);
				}
				status = validateOutput();
			}
			break;

		//invalid number of arguments: print error, set status to quit
		default:
			printf("Error: Invalid number of arguments, Exiting...\n");
			status = 0;
	}

	//create listing and temporary files
	if(status != 0)
	{
		status = createListing();
		if(status != 0)
		{
			status = createTemporary();
		}
	}

	return status;
}


/*
* Description:
*				Validates the input file
* Parameters:
*               None
* Returns:
*               Nothing
*/
int validateInput()
{
	int status = 1;
	int validFileBool = 0;
	
	if (strcmp(inputFileName, "") == 0) {
		printf("No input file provided. Exiting program...\n");
		status = 0;
	} else {
		do {
			//add extension if necessary
			addIn();

			//check if file exists-- if not prompt for a new filename, else terminate loop
			if (!(inFile = fopen(inputFileName, "r"))) {
				printf("Input file does not exist. Please enter the name of the input file: ");
				gets(inputFileName);
			}
			else {
				//terminate loop when input is valid
				validFileBool = 1;
			}

			//if the user enters nothing, they quit the program, changing the status to 0 (quit status)
			if (strcmp(inputFileName, "") == 0) {
				printf("No input file provided. Exiting program...\n");
				status = 0;
			}
		} while (status == 1 && validFileBool == 0);
	}

	return status;
}

/*
* Description:
*				Validates the output file
* Parameters:
*               None
* Returns:
*               Nothing
*/
int validateOutput() {
	int status = 1;
	char userChoice[16];
	int i;
	for (i = 0; i < 16; i++) {
		userChoice[i] = ' '; //populates since user could enter "" and strCmp wouldnt terminate
	}
	
	bool rename = true;			//set to true to get inside the first loop

	//add default extension if needed
	addOut();

	//check for existance of out file (not actually opening the file yet)
	while (rename && fopen(outputFileName, "r") != NULL) {
		rename = false;

		printf("File already exists.\n");

		//get the user's decision to overwrite, rename, or quit
			printf("Enter '*' to overwrite the file, a new file name, or enter to quit.\n");
			gets(userChoice);

			if(!strcmp(userChoice, "*")) {
				//overwrite the file
				createBackup();
				outFile = fopen(outputFileName, "w");
			} else if(strcmp(userChoice, "") == 0) {
				//quit the program
				status = 0;
			} else {
				//rename the file
				strcpy(outputFileName, userChoice);
				addOut();

				rename = true;
			}
	}

	if((outFile = fopen(outputFileName, "r"))) {
		fclose(outFile);
		outFile = fopen(outputFileName, "w");
	} else {
		//you have to reopen the output file for writing after opening it to see if it existed
		fclose(outFile);
		outFile = fopen(outputFileName, "w");
	}

	return status;
}

/*
* Description:
*				Adds .in to the file name if there isn't a file extension
* Parameters:
*               None
* Returns:
*               Nothing
*/
void addIn()
{
	int status = 1;
	int i, index;
	bool found = containsExtension(inputFileName);

	//if '.' not found, add the .in extension
	if(!found)
	{
		//not found, append default extension
		strcat(inputFileName, ".in");

	}
}

/*
* Description:
*               Adds extension if there is none
* Parameters:
*               None
* Returns:
*               Nothing
*/
void addOut() {
	bool found = containsExtension(outputFileName);

	if (!found) {
		//append .out
		strcat(outputFileName, ".c");
	}
}

/*
* Description:
*				Determines if passed fileName contains a valid extension (fileName.fileExtension)
* Parameters:
*				fileName as a pointer to a character array
* Returns:
*				Boolean representing valid file extension (true), or invalid extension (false)
*/
bool containsExtension(char *fileName) {
	int i = 0;
	bool found = false;

	//search for the last '.' in the file name
	for (i = strlen(fileName) - 1; i >= 0; i--) {
		if (fileName[i] == '.') {
			//determine if fileName ends in N # of periods - eg: file.  file..  file...  file....
			if (i + 1 == strlen(fileName)) {
				//invalid extension
				found = false;
			}
			else {
				//terminating character is not period, valid extension
				found = true;
			}

			//only care about last period-->terminate
			i = 0;
		}
	}

	return found;
}

/*
* Description:
*				Removes the extension from a passed character array
* Parameters:
*				Char pointer of the string with a valid file extension
* Returns:
*				Pointer to character array representing the string without the file extension
* Notes:
*				Must contain a string with a valid extension
*				Does not modify the passed character array
*/
char* removeExtension(char *fileNameWith) {
	char fileNameWithout[MAX_LENGTH];
	int index = 0;

	int i;

	//find index of last period
	for (i = strlen(fileNameWith) - 1; i >= 0; i--) {
		if (fileNameWith[i] == '.') {
			index = i;
			i = -1;
		}
	}

	//construct new string excluding .
	for (i = 0; i < index; i++) {
		fileNameWithout[i] = fileNameWith[i];
	}

	//add terminating character
	fileNameWithout[index] = '\0';
	strcpy(fileNoExtension, fileNameWithout);
	return fileNoExtension;
}

void createBackup()
{
	char bakFileName[MAX_LENGTH];
	char tempBakFileName[MAX_LENGTH];
	char c;
	FILE *tempInFile;
	FILE *bakFile;
	int counter = 1;

	//Get "outputFileName.bak"
	strcpy(bakFileName, removeExtension(outputFileName));
	strcat(bakFileName, ".bak");

	//If a bak file exists, overwrite its contents (we arent saving backups, merely replacing)	
	//open files for copying data
	tempInFile = fopen(outputFileName, "r");
	bakFile = fopen(bakFileName, "w");

	//copy data into .bak file
	c = fgetc(tempInFile);
	while(c != EOF)
	{
		fputc(c, bakFile);
		c = fgetc(tempInFile);
	}

	//close files
	fclose(tempInFile);
	fclose(bakFile);
}



//Creates the name for the listing file, and backs up a listing file if it exists. Deletes old backups
int createListing()
{
	char listFileName[MAX_LENGTH];
	char backupListFileName[MAX_LENGTH];
	FILE* backupListFile;
	FILE* tempInFile;
	char tempChar;
	int counter = 1;
	int status = 1;

	//Get "outputFileName.lis"
	strcpy(listFileName, removeExtension(outputFileName));
	strcat(listFileName, ".lis");

	//when list file exists, backup (and delete previous backups)
	if(listFile = fopen(listFileName, "r")) {
		fclose(listFile);

		//build backup list file name
		strcpy(backupListFileName, removeExtension(listFileName));
		strcat(backupListFileName, "-Backup.lis");

		//delete previous backup file (only saving singular backup)
		remove(backupListFileName);

		//copy contents of listFile to backup of list file
		tempInFile = fopen(listFileName, "r");
		backupListFile = fopen(backupListFileName, "w");
		tempChar = fgetc(tempInFile);
		while(tempChar != EOF) {
			fputc(tempChar, backupListFile);
			tempChar = fgetc(tempInFile);
		}
		//contents backed up, close
		fclose(tempInFile);
		fclose(backupListFile);
	}

	//open listing file
	if(!(listFile = fopen(listFileName, "w")))
	{
		status = 0;
	}

	return status;
}

int createTemporary()
{
	int counter = 1;
	int status = 1;
	char backupTempFileName[MAX_LENGTH];
	char tempChar;
	FILE* backupTempFile;
	FILE* tempInFile;

	//Get "outputFileName.temp"
	strcpy(tempFileName, removeExtension(outputFileName));
	strcat(tempFileName, ".temp");

	//when temp file exists, backup (and delete previous backups)
	if(tempFile = fopen(tempFileName, "r")) {
		fclose(tempFile);

		//build backup temp file name
		strcpy(backupTempFileName, removeExtension(tempFileName));
		strcat(backupTempFileName, "-Backup.temp");

		//delete previous backup file (only saving singular backup)
		remove(backupTempFileName);

		//copy contents of tempFile to backup of temp file
		tempInFile = fopen(tempFileName, "r");
		backupTempFile = fopen(backupTempFileName, "w");
		tempChar = fgetc(tempInFile);
		while(tempChar != EOF) {
			fputc(tempChar, backupTempFile);
			tempChar = fgetc(tempInFile);
		}

		//contents copied, close
		fclose(tempInFile);
		fclose(backupTempFile);
	} 



	//open temp file
	if(!(tempFile = fopen(tempFileName, "w")))
	{
		status = 0;
	}

	return status;
}

//close files if they are open
void fileClose()
{
	if(inFile != NULL)
	{
		fclose(inFile);
	}
	if(outFile != NULL)
	{
		fclose(outFile);
	}
	if(listFile != NULL)
	{
		fclose(listFile);
	}
	if(tempFile != NULL)
	{
		fclose(tempFile);
	}
}



