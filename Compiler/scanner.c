/*
* Daniel Nash (nas8662@pennwest.edu), Kevin Reisch (rei3819@pennwest.edu), Dave Guest (gue4713@pennwest.edu)
* Group 3
* CSC 460 - Language Translations
* Compiler - Parser, Assignment 3
*/

#include "scanner.h"

//initializes program ; utilizes infile & listing file that are in .h of file_util, no passing req'd
void start_up(FILE* inFile, FILE* listFile) {
	// listfile_line_count = 1;
    // error_count = 0;
	// init_newline_listfile(listFile, inFile);
}

//print error count to listFile
void wrap_up(FILE *listFile) {
	int_to_str(error_count);
	char append_me[20];
	if(error_count == 1){
		strcpy(append_me, " Lexical Error Detected");
	}
	else {
		strcpy(append_me, " Lexical Errors Detected");
	}
	fputs("\n", listFile);
	fputs(int_as_str, listFile); //int_as_str global in scanner.h
	fputs(append_me, listFile);
}

//scans input file for a token
enum tokens scanner(char* token_buffer, FILE* inFile, FILE* outFile, FILE* listFile, bool peek) {
	char c;
	enum tokens token;

	clear_buffer(token_buffer);

	//skip white space, get first non-whitespace character
	c = skip_whitespace(c, inFile, listFile, peek);

	//if the character is alpha, read the string until not alpha or number
	if (isalpha(c)) {
		//add the characters to the token buffer and listing file
		while (isalpha(c) || isdigit(c)) {

			add_char(token_buffer, c);
			c = fgetc(inFile);

			if (c == '\n' && !peek) {
				init_newline_listfile(listFile, inFile);
			}
		}
		
		//check if token buffer is a reserved word
		token = check_reserved(token_buffer);

		//put back the the ending character if it wasn't a new line
		if (c != '\n') {
			ungetc(c, inFile);
		}

	} 
	else if(isdigit(c)) {
		c = get_digit(c, token_buffer, inFile, listFile, peek);
		token = INTLITERAL;

	} else if(c == '-') {
		//determine if comment, negative, or minus sign

		add_char(token_buffer, c);
		
		//peek at next character
		c = fgetc(inFile);

		if (c == '-') {
			//is comment: copy characters from rest of line into listFile and token_buffer

			c = get_comment(c, token_buffer, listFile, inFile, peek);

			token = COMMENT;

		} else if(isdigit(c)) {
			//is negative integer: token = INTLITERAL

			c = get_digit(c, token_buffer, inFile, listFile, peek);

			token = INTLITERAL;

		} else {
			//is minus op, put the character back

			ungetc(c, inFile);
			token = MINUSOP;

		}
	} else {
		token = token_ident(c, token_buffer, inFile, listFile);
	}

    if (token == ERROR && !peek) {
        lexical_error_to_listfile(listFile, token_buffer);
    }

	return token;
}

//skips whitespace in the infile, returns first nonwhitespace char. Preserves whitespace in listFile
char skip_whitespace(char c, FILE *inFile, FILE* listFile, bool peek) {
	do {
		c = fgetc(inFile);

		if (c == '\n' && !peek) {
			init_newline_listfile(listFile, inFile);
		}
	} while (c == ' ' || c == '\n' || c == '\t');
}

char get_comment(char c, char* token_buffer, FILE* listFile, FILE* inFile, bool peek) {
	while(c != '\n' && c != EOF) {
		add_char(token_buffer, c);
		c = fgetc(inFile);

		if (c == '\n' && !peek) {
			init_newline_listfile(listFile, inFile);
		}
	}
	//put back the the ending character if it wasn't a new line
	if(c != '\n')
	{
		ungetc(c, inFile);
	}
}

//initializes newline in list file while preserving inFile pointer position
void init_newline_listfile(FILE* listFile, FILE* inFile) {
	//save file position of infile
	fpos_t hold_position;
	fgetpos(inFile, &hold_position);

	fprintf(listFile, "%d.\t", listfile_line_count);
	listfile_line_count++;

	//get contents of next line in the inFile
	char c = ' ';
	int line_char_count = 0;
	c = fgetc(inFile);
	while (c != '\n' && c != EOF) {
		fputc(c, listFile);
		c = fgetc(inFile);
		line_char_count++;
	}
	fputc('\n', listFile);

	//return inFile to original position
	fsetpos(inFile, &hold_position);
}

//converts positive integer, convert_me, into a string stored into int_as_str global char array
//int_as_str is global defined in scanner.h to circumvent issues char pointers
void int_to_str(int convert_me) {
	//convert int to char array for printing
	char temp_convert_me[10];
	char convert_to_char[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
	int i;

	//ensure strings are null terminated so string functions work
	for (i = 0; i < 10; i++) {
		int_as_str[i] = '\0';
		temp_convert_me[i] = '\0';
	}

	//convert integer to char array
	int index = 0;
	int temp_hold = convert_me;
	int remainder_int = 0;

	do {
		remainder_int = temp_hold % 10; //get last digit in num
		temp_hold = temp_hold / 10; //get new value (C rounds towards 0)
		temp_convert_me[index] = convert_to_char[remainder_int]; //map digit to char array
		index++; 
	} while (temp_hold > 0 && index < 9);

	//integer is created backwards as string, thus, print in reverse
	index = 0;
	for (i = strlen(temp_convert_me) - 1; i >= 0; i--) {
		int_as_str[index] = temp_convert_me[i];
		index++;
	}
}


//populates token_buffer with the digit and adds to list file
char get_digit(char c, char* token_buffer, FILE* inFile, FILE* listFile, bool peek) {
	while(c != ' ' && c != '\n' && c != EOF && isdigit(c)) {
		add_char(token_buffer, c);			//might need to extract value later
		c = fgetc(inFile);
		if (c == '\n' && !peek) {
			init_newline_listfile(listFile, inFile);
		}
	}

	//put back the the ending character if it wasn't a new line
	if(c != '\n') {
		ungetc(c, inFile);
	}
}

// clears a buffer
void clear_buffer(char * buffer) {
	memset(buffer, 0, strlen(buffer));
}

//returns the token of the string
enum tokens check_reserved(char * token_buffer) {
	enum tokens token = ERROR;
	char temp_buffer[MAX_TOKEN_ARR_SIZE];
	int i;

	for(i = 0; i < MAX_TOKEN_ARR_SIZE; i++) {
		temp_buffer[i] = tolower(token_buffer[i]);
	}

	//check every reserved word
	if(!strcmp(temp_buffer, "begin"))
	{
		token = BEGIN;
	}
	else if(!strcmp(temp_buffer, "end"))
	{
		token = END;
	}
	else if(!strcmp(temp_buffer, "read"))
	{
		token = READ;
	}
	else if(!strcmp(temp_buffer, "write"))
	{
		token = WRITE;
	}
	else if(!strcmp(temp_buffer, "if"))
	{
		token = IF;
	}
	else if(!strcmp(temp_buffer, "then"))
	{
		token = THEN;
	}
	else if(!strcmp(temp_buffer, "else"))
	{
		token = ELSE;
	}
	else if(!strcmp(temp_buffer, "endif"))
	{
		token = ENDIF;
	}
	else if(!strcmp(temp_buffer, "while"))
	{
		token = WHILE;
	}
	else if(!strcmp(temp_buffer, "endwhile"))
	{
		token = ENDWHILE;
	}
	else if(!strcmp(temp_buffer, "false"))
	{
		token = FALSEOP;
	}
	else if(!strcmp(temp_buffer, "true"))
	{
		token = TRUEOP;
	}
	else if(!strcmp(temp_buffer, "null"))
	{
		token = NULLOP;
	}
	else
	{
		//if it isn't a reserved word then it is a variable
		token = ID;
	}

	return token;
}

//prints lexical error to listing file, increments errorCount for total errors
void lexical_error_to_listfile(FILE* listFile, char* token_buffer) {
    fprintf(listFile, "Lexical Error in line %d. %s not recognized.\n", listfile_line_count - 1, token_buffer);
    error_count++; //global defined in scanner.h
}

//identifies misc tokens
enum tokens token_ident(char inChar, char * token_buffer, FILE * inFile, FILE * listFile) {
	enum tokens token = ERROR;
	char c;

	//to find actual token
	add_char(token_buffer, inChar);
	c = fgetc(inFile);

	//go through symbols to find token type
	switch(inChar)
	{
		case '(':
			token = LPAREN;
			ungetc(c, inFile);
			break;
		case ')':
			token = RPAREN;
			ungetc(c, inFile);
			break;
		case ';':
			token = SEMICOLON;
			ungetc(c, inFile);
			break;
		case ',':
			token = COMMA;
			ungetc(c, inFile);
			break;
		case '+':
			token = PLUSOP;
			ungetc(c, inFile);
			break;
		case '*':
			token = MULTOP;
			ungetc(c, inFile);
			break;
		case '/':
			token = DIVOP;
			ungetc(c, inFile);
			break;
		case '!':
			token = NOTOP;
			ungetc(c, inFile);
			break;
		case '=':
			token = EQUALOP;
			ungetc(c, inFile);
			break;
		case EOF:
			token = SCANEOF;
			ungetc(c, inFile);
			strcpy(token_buffer, "EOF");
			break;
		case ':':						//2 character symbols, := or error
			if(c == '=')
			{
				token = ASSIGNOP;
				add_char(token_buffer, c);
			}
			else
			{
				token = ERROR;
				ungetc(c, inFile);
			}
			break;
		case '<':						// < <> <=
			if(c == '=')
			{
				token = LESSEQUALOP;
				add_char(token_buffer, c);
			}
			else if(c == '>')
			{
				token = NOTEQUALOP;
				add_char(token_buffer, c);
			}
			else
			{
				token = LESSOP;
				ungetc(c, inFile);
			}
			break;
		case '>':						// > >=
			if(c == '=')
			{
				token = GREATEREQUALOP;
				add_char(token_buffer, c);
			}
			else
			{
				token = GREATEROP;
				ungetc(c, inFile);
			}
			break;
		default:
			token = ERROR;
			ungetc(c, inFile);
	}

	return token;
}

//adds a character to the buffer
void add_char(char * token_buffer, char add_me) {
	strncat(token_buffer, &add_me, 1);
}


















