/*
* Daniel Nash (nas8662@pennwest.edu), Kevin Reisch (rei3819@pennwest.edu), Dave Guest (gue4713@pennwest.edu)
* Group 3
* CSC 460 - Language Translations
* Compiler - Parser, Assignment 3
*/

// includes fileopen routine as ell as support routines for the fileopen routine
// (eg: get_file_name, file_close, check_file,...etc)
#ifndef FILE_UTIL_H
#define FILE_UTIL_H

#define MAX_LENGTH 100	//file name length

#include <stdio.h> 		//standard input in and out
#include <string.h>		//String manipulation-- may not be needed-- C uses char arrays for string
#include <stdbool.h>

int fileOpen(int, char* []);			//opens the input and output files
int validateInput();					//makes sure the input file is valid
int validateOutput();					//makes sure the output file is valid
void addIn();							//adds the .in file extension
void addOut();							//adds the .out file extension
bool containsExtension(char*);			//checks to see if a file has an extension
char* removeExtension(char*);			//returns a file name without the extension
void createBackup();					//creates the backup file
int createListing();					//creates the listing file
int createTemporary();					//creates the temporary file
void fileClose();						//closes any open files

//input, output, and temporary file names
char inputFileName[MAX_LENGTH];
char outputFileName[MAX_LENGTH];
char tempFileName[MAX_LENGTH];
char fileNoExtension[MAX_LENGTH];
char file_path_str[MAX_LENGTH*2]; //holds file path for use later

//files: input output listing and temporary
FILE *inFile;
FILE *outFile;
FILE *listFile;
FILE *tempFile;

#endif
