/*
* Daniel Nash (nas8662@pennwest.edu), Kevin Reisch (rei3819@pennwest.edu), Dave Guest (gue4713@pennwest.edu)
* Group 3
* CSC 460 - Language Translations
* Compiler - Parser, Assignment 3
*/

#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_TOKEN_ARR_SIZE 100

enum tokens {
	BEGIN = 0, END = 1, READ = 2, WRITE = 3,
	IF = 4, THEN = 5, ELSE = 6, ENDIF = 7,
	WHILE = 8, ENDWHILE = 9, ID = 10, INTLITERAL = 11,
	FALSEOP = 12, TRUEOP = 13, NULLOP = 14, LPAREN = 15,
	RPAREN = 16, SEMICOLON = 17, COMMA = 18, ASSIGNOP = 19,
	PLUSOP = 20, MINUSOP = 21, MULTOP = 22, DIVOP = 23,
	NOTOP = 24, LESSOP = 25, LESSEQUALOP = 26, GREATEROP = 27,
	GREATEREQUALOP = 28, EQUALOP = 29, NOTEQUALOP = 30, SCANEOF = 31,
	ERROR = 32, COMMENT = 33
};

//array mapped to index positions of enum
static const char *string_tokens[] = {
	"BEGIN     ", "END       ", "READ      ", "WRITE     ",
	"IF        ", "THEN      ", "ELSE      ", "ENDIF     ",
	"WHILE      ", "ENDWHILE  ", "ID        ", "INTLITERAL",
	"FALSEOP   ", "TRUEOP    ", "NULLOP    ", "LPAREN    ",
	"RPAREN    ", "SEMICOLON ", "COMMA     ", "ASSIGNOP  ",
	"PLUSOP    ", "MINUSOP   ", "MULTOP    ", "DIVOP     ",
	"NOTOP     ", "LESSOP    ", "LESSEQUALOP", "GREATEROP",
	"GREATEREQUALOP", "EQUALOP   ", "NOTEQUALOP", "SCANEOF   ",
	"ERROR     ", "COMMENT   "
};

int listfile_line_count;
int error_count;
char int_as_str[10];

void start_up(FILE*, FILE*); //initializes program ; utilizes infile, outfile, listing file that are in .h of file_util, no passing req'd
void wrap_up(FILE*);
void int_to_str(int);
enum tokens scanner(char*, FILE *, FILE *, FILE *, bool);
char skip_whitespace(char, FILE *, FILE *, bool);
void init_newline_listfile(FILE*, FILE*);
void clear_buffer(char *); // clears the buffer
enum tokens check_reserved(char *); //returns the token of the string
void lexical_error_to_listfile(FILE *, char *);  //prints lexical error in listFile
enum tokens token_ident(char, char *, FILE *, FILE *);  //identifies misc tokens
void add_char(char *, char); //adds a character to the buffer
char get_comment(char , char *, FILE*, FILE*, bool peek);
char get_digit(char, char*, FILE*, FILE*, bool peek);

#endif
