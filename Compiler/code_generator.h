#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "file_util.h"


#define MAX_LEN_STR 30
#define MAX_NUM_OF_STR 5
#define MAX_SYM_TABLE_LEN 30
#define MAX_SYM_TABLE_STR_LEN 10
#define MAX_RECORD_STR_LEN 10

//create memory allocation for the variable sized array
//realized structure
//    [0] [1] [2] [3] [4] [5] [6]... [19]
//[0] "S" "T" "R" "I" "N" "G" "1"    "\0"
//[1] "S" "T" "R" "I" "N" "G" "2"    "\0"
//[2] "S" "T" "R" "I" "N" "G" "3"    "\0"
//[3] "S" "T" "R" "I" "N" "G" "4"    "\0"
//[4] "S" "T" "R" "I" "N" "G" "5"    "\0"
char generate_arr[MAX_NUM_OF_STR][MAX_LEN_STR];

char str_temp_num[MAX_LEN_STR]; //str = temp<temp_id_num>
int temp_id_num;

//array to print string of days of week rather than digit
static const char *days_of_week[] = {
	"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"
};

static const char *months_of_year[] = {
	"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"
};


//record declarations
enum exp_record_type {
	ID_EXP = 0, 
	LITERAL_EXP = 1, 
	TEMP_EXP = 2
};
struct op_record {
	//in the notes he says "only needs to hold one char and the null terminator", but we can have multichar op's
	//such as <>, therefore we need three total spaces (I would assume)
	char op[MAX_RECORD_STR_LEN];
};
struct exp_record {
	/*enum exp_record_type{
		ID_EXP = 0,
		LITERAL_EXP = 1,
		TEMP_EXP = 2
	};*/
	
	char op[MAX_RECORD_STR_LEN];
	enum exp_record_type rec_type;
};

static const char *symbol_record_types_str[] = {
	"NULL", "INTEGER", "FLOAT"
};

struct symbol_record {
	char id_name[MAX_SYM_TABLE_STR_LEN + 1]; // max length == 10 + terminator, '\0'
};
struct symbol_record symbol_table[MAX_SYM_TABLE_LEN];

//action routines
void action_routine_start();
void action_routine_assign(struct exp_record, struct exp_record);
void action_routine_read_id(struct exp_record);
void action_routine_write_expr(struct exp_record);
struct exp_record action_routine_gen_infix(struct exp_record, struct exp_record, struct op_record);
struct exp_record action_routine_process_literal(char*);
struct exp_record action_routine_process_id(char*);
struct op_record action_routine_process_op(char*);
void action_routine_finish();

//additional functions
bool lookup(char*);
void enter(char*);
void check_id(char*);
void generate();
char* get_temp();

//extra functions to handle the generate_arr multidimensional array
//can be removed if different approach is taken
void clear_generate_arr();
int get_generate_arr_size();
bool add_to_generate_arr(char*);
void print_generate_arr();

void print_symbol_table();
int first_available_index_symbol_table();

void clear_exp_record_op_parameter(struct exp_record*);


#endif

