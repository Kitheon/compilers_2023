#include "code_generator.h"
#include "parser.h"
#include "scanner.h"
#include <time.h>
#include <stdlib.h>


//------------------ACTION ROUTINES------------------

//write a descriptive heading to the listing and output files
void action_routine_start() {
	printf("\nstart action_routine_start\n");
	time_t t = time(NULL);
	struct tm tm = *localtime(&t);
	
	//modify file_path_str to show input file
	int i;
	int index = 0;
	//find last \ in path
	for (i = 0; i < strlen(file_path_str); i++) {
		if (file_path_str[i] == '\\') {
			index = i;
		}
	}

	//clear infile_path to avoid extra chars when using string functions
	char infile_path[MAX_LENGTH * 2];
	for (i = 0; i < MAX_LENGTH * 2; i++) {
		infile_path[i] = '\0';
	}

	//create absolute path for input file
	memcpy(infile_path, file_path_str, sizeof(char)*index + 1); //copy up to index position (+ 1 to include last \\)
	strcat(infile_path, inputFileName);

	//print description to output file
	fprintf
	(
		outFile,
		"/*C Program of %s program %s\n %s %s %d %02d:%02d:%02d %d*/ \n\n", 
		removeExtension(inputFileName), infile_path, days_of_week[tm.tm_wday], months_of_year[tm.tm_mon], tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec, tm.tm_year + 1900
	);

	//print description to list file
	fprintf
	(
		listFile,
		"\\*C Program of %s program %s\n %s %s %d %02d:%02d:%02d %d*\\ \n\n", 
		removeExtension(inputFileName), infile_path, days_of_week[tm.tm_wday], months_of_year[tm.tm_mon], tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec, tm.tm_year + 1900
	);

	fprintf(outFile, "#include<stdio.h>\n");
	fprintf(outFile, "main()\n");
	fprintf(outFile, "{\n");


	//intialize symbol table--> not necessary, initialized in code_generator.h



	//initialize global variables
	temp_id_num = 0;
	listfile_line_count = 1; //scanner.h
    error_count = 0; //scanner.h
	
	//initialize list file
	init_newline_listfile(listFile, inFile); //scanner.c
	printf("\nend action_routine_start\n");
}
void action_routine_assign(struct exp_record left_expr_record, struct exp_record right_expr_record) {
	//it will receive two expression records: One for the LHS and one for the RHS of assignment
	//it will call generate() passing the two contents of the expression records along with the "=" so that 
	//    a correct C assignment is created
	//ie: assign(target, soruce); would generate X = Temp1; in the temp file.
	printf("start action_routine_assign\n");

	//put id's into symbol table
	if(left_expr_record.rec_type != LITERAL_EXP){
		check_id(left_expr_record.op);
	}
	if(right_expr_record.rec_type != LITERAL_EXP){
		check_id(right_expr_record.op);
	}

	//generate LHS in C
	char c_code_str[MAX_LEN_STR];
	int i;
	for (i = 0; i < MAX_LEN_STR;i ++) {
		c_code_str[i] = '\0';
	}

	//LHS append
	strcpy(c_code_str, left_expr_record.op);

	//equal to append
	strcat(c_code_str, " = ");

	//RHS append
	strcat(c_code_str, right_expr_record.op);

	//terminate C line
	strcat(c_code_str, ";\n");
	
	//expression is in the generate_arr, now print it to the output file
	add_to_generate_arr(c_code_str);
	generate();

	// printf("before generate array:\n"); //TeSTING
	// print_generate_arr(); //testing

	printf("end action_routine_assign: %s\n", c_code_str);
}

void action_routine_read_id(struct exp_record record_is) {
	//generates the code for the read statement
	//receives an expresion record and generates a scanf statement
	//ie: scanf("%d", &x);
	printf("start action_routine_read_id\n");
	
	//put symbol into table
	if(record_is.rec_type != LITERAL_EXP){
		check_id(record_is.op);
	}

	char c_code_str[MAX_LEN_STR];
	
	//produce C line, add to array, and print to output
	sprintf(c_code_str, "scanf(\"%%d\", &%s);\n", record_is.op);
	add_to_generate_arr(c_code_str);
	generate();

	print_symbol_table();


	printf("end action_routine_read_id\n");
}
void action_routine_write_expr(struct exp_record record_is) {
	//it wil receive an expression record and generate a printf statement
	//ie: printf("%d\n",x);
	printf("start action_routine_write_expr\n");

	//put symbols into table
	if(record_is.rec_type != LITERAL_EXP){
		check_id(record_is.op);
	}

	char c_code_str[MAX_LEN_STR];

	//produce C line, add to array, and print to output
	sprintf(c_code_str, "printf(\"%%d\", %s);\n", record_is.op);
	add_to_generate_arr(c_code_str);
	generate();

	printf("end action_routine_write_expr\n");
}
struct exp_record action_routine_gen_infix(struct exp_record left_expr_record, struct exp_record right_expr_record, struct op_record operation_record) {
	//it will accept two expression records for the LHS and one for the RHS and an operation record
	//it then creates a third exp record and sets its kind to TEMPEXPR
	//it sets its string to a new TempID via get_temp
	//it generates C code for assignemnt to the generated temp variable 
	//ie: Temp5 = X + 7;
	printf("start action_routine_gen_infix\n");
	
	//put symbols into table
	if(left_expr_record.rec_type != LITERAL_EXP){
		check_id(left_expr_record.op);
	}
	if(right_expr_record.rec_type != LITERAL_EXP){
		check_id(right_expr_record.op);
	}

	//create temp expr record
	struct exp_record temp_expr;
	clear_exp_record_op_parameter(&temp_expr);
	temp_expr.rec_type = TEMP_EXP;
	strcpy(temp_expr.op, get_temp());
	printf("temp_expr.op:%s\n", temp_expr.op);

	//build the string
	char c_code_str[MAX_LEN_STR];
	int i;
	for (i = 0; i < MAX_LEN_STR; i++) {
		c_code_str[i] = '\0';
	}

	enter(temp_expr.op);

	strcat(c_code_str, temp_expr.op);
	strcat(c_code_str, " = ");
	strcat(c_code_str, left_expr_record.op);
	strcat(c_code_str, " ");
	strcat(c_code_str, operation_record.op);
	strcat(c_code_str, " ");
	strcat(c_code_str, right_expr_record.op);
	strcat(c_code_str, ";\n");
	
	//remove first character from string bc it's wonky


	//add item to the generate array
	add_to_generate_arr(c_code_str);
	printf("c_code:%s\n", c_code_str);

	//print c code to outupt
	generate();

	printf("end action_routine_gen_infix\n");

	return temp_expr;
}

//generates the code for the literal semantic record
struct exp_record action_routine_process_literal(char* token_buffer) {
	//it creates an expresion record and sets its kind to LITERALEXPR
	//it sets its string to the contents of the token buffer which is the number
	//we maintain the number as a string since we need to output it later vai a C printf
	//it then returns the literal expression record
	printf("start action_routine_process_literal\n");


	struct exp_record literal_exp_record;
	clear_exp_record_op_parameter(&literal_exp_record);
	literal_exp_record.rec_type = LITERAL_EXP;
	strcpy(literal_exp_record.op, token_buffer);
	printf("/n/n/n---->%s<--------\n\n\n", token_buffer);

	printf("end action_routine_process_literal\n");

	return literal_exp_record;
}


struct exp_record action_routine_process_id(char* token_buffer) {
	 //it creates an expression record and sets its kind to IDEXPR
	 //it sets its string to the contents of the token buffer which is the ID
	 //it then returns that id expr record
	 printf("start action_routine_process_id\n");

	struct exp_record id_exp_record;
	clear_exp_record_op_parameter(&id_exp_record);
	id_exp_record.rec_type = ID_EXP;
	strcpy(id_exp_record.op, token_buffer);

	printf("end action_routine_process_id\n");

	return id_exp_record;
}


//generates the code for the ID semantic record
struct op_record action_routine_process_op(char* token_buffer) {
	//it creates an operation record
	//it sets its string to the type of operation specified, some translation may be needed for =, <>, true, and false so we need to decode the token instead of using the token buffer
	//it then returns the operation record
	printf("start action_routine_process_op\n");

	struct op_record op_exp_record;
	bool is_false_op = strcmp(token_buffer, "FALSEOP") == 0;
	bool is_true_op = strcmp(token_buffer, "TRUEOP") == 0;
	bool is_null_op = strcmp(token_buffer, "NULLOP") == 0;
	bool is_not_equal = strcmp(token_buffer, "<>") == 0;
	bool is_equal_relational = strcmp(token_buffer, "=") == 0;

	//cases when we cannot simply copy from token_buffer
	if (is_false_op) {
		strcpy(op_exp_record.op, "false");
	}
	else if (is_true_op) {
		strcpy(op_exp_record.op, "true");
	}
	else if (is_null_op) {
		strcpy(op_exp_record.op, "NULL");
	}
	else if (is_not_equal) {
		strcpy(op_exp_record.op, "!=");
	}
	else if (is_equal_relational) {
		strcpy(op_exp_record.op, "==");
	} else {
		//can copy directly from token buffer
		strcpy(op_exp_record.op, token_buffer);
	}

	printf("end action_routine_process_op\n");

	return op_exp_record;
}
void action_routine_finish() {
	//completes the intermediate C code file and other finalizations
	//write a descriptive closing to the listing and output files
	//concatenates the two parts of the final C code--> the output file + temp file
	printf("start action_routine_finish\n");

	//??complete intermediate C code file and other finalizations??
	
	//declare variables in output file
	int i = 0;
	for(i = 0; i < MAX_SYM_TABLE_LEN; i++){
		if(strlen(symbol_table[i].id_name) != 0){
			fprintf(outFile, "int %s;\n", symbol_table[i].id_name);
		}
	}
	fprintf(outFile, "\n");

	//concatenate outfile with the temp file
	//fputs("\nin actin_routine_finish(). tempFile contents appended to outfile", tempFile);
	fclose(tempFile);
	tempFile = fopen(tempFileName, "r");
	char c;
	c = fgetc(tempFile);

	while (c != EOF) {
		fputc(c, outFile);
		c = fgetc(tempFile);
	}
	
	//wrap up output file
	fprintf(outFile, "return 0;\n");
	fprintf(outFile, "}\n");
	
	

	//write a descriptive closing to the listing and output files
	if(syntax_error_count >= 1 || error_count >= 1){
		fprintf(listFile, "\n%d Syntax Error Detected", syntax_error_count);
		fprintf(outFile, "/*PROGRAM COMPILED WITH %d SYNTAX ERRORS AND %d LEXICAL ERRORS*/", syntax_error_count, error_count);
	}
	else{
		fprintf(listFile, "\n%d Syntax Errors Detected", syntax_error_count);
		fprintf(outFile, "/*PROGRAM COMPILED WITH NO ERRORS*/");
	}

	printf("end action_routine_finish\n");
}


//------------------ADDITIONAL HELPER FUNCTIONS//------------------

bool lookup(char* string_to_check) {
	//check to see if symbol exists in the symbol table
	//symbol table is an array of strings for the symbols used in the program
	int i;
	int j;
	bool difference_in_string = false;
	bool exists = false;

	while (!exists && i < MAX_SYM_TABLE_LEN) {
		difference_in_string = strcmp(symbol_table[i].id_name, string_to_check) != 0;

		if (!difference_in_string) {
			exists = true;
		}

		i++;
	}

	return exists;
}

//accepts string and adds that symbol with its type to the symbol table
void enter(char* string_to_add) {
	printf("start enter(). Want to enter: %s\n", string_to_add);
	struct symbol_record add_record;
	int index = 0;

	//add to symbol table if meets criterea
	if (strlen(string_to_add) < MAX_SYM_TABLE_STR_LEN && !lookup(string_to_add)) {
		//find available location
		index = first_available_index_symbol_table();
		printf("Symbol table before\n");
		print_symbol_table();
		//if space in symbol_table, add record
		if (index != -1) {
			strcpy(add_record.id_name, string_to_add);
			symbol_table[index] = add_record;
		}
		printf("Symbol table before\n");
		print_symbol_table();
		printf("\n");
		printf("in if of enter(). Entered: %s\n", add_record.id_name);
	}
	printf("end enter()\n");
}


//uses lookup to see if the ID exists and uses enter and generate to create the symbol if it DNE
void check_id(char* str_id) {
	bool exists = lookup(str_id);
	if (!exists) {
		// add_to_generate_arr(str_id);
		printf("\nin check_id, entering: %s\n", str_id);
		enter(str_id);
		// generate();
	}

	//add_to_generate_arr(str_id);
	generate();
}




//this will need to be modified
//accepts up to five strings as parameters (we are using global array) and writes them to the temp file with a ";" at the end 
// arr_of_strings[MAX_NUM_OF_STR][MAX_LEN_STR]
// this structure is declared in code_generator.h as generate_arr[MAX_NUM_OF_STR][MAX_LEN_STR]
// he talks about passing it and made a point of talking about in class, so we should pass
//
// realized structure
//    [0] [1] [2] [3] [4] [5] [6]... [19]
//[0] "S" "T" "R" "I" "N" "G" "1"    "\0"
//[1] "S" "T" "R" "I" "N" "G" "2"    "\0"
//[2] "S" "T" "R" "I" "N" "G" "3"    "\0"
//[3] "S" "T" "R" "I" "N" "G" "4"    "\0"
//[4] "S" "T" "R" "I" "N" "G" "5"    "\0"
void generate() {
	//arr_of_strings <= 5
	//array_length tells size of passed array of strings
	//max size of string must be set via preprocessor directive (or constant). Cannot be variable
	int array_length = get_generate_arr_size();
	int index = 0;
	int string_position = 0;
	char temp_str[MAX_LEN_STR];

	while (index < array_length) {

		//copy each char individually; memcpy and strcpy dont seem to work with 2D array
		for (string_position = 0; string_position < MAX_LEN_STR; string_position++) {
			temp_str[string_position] = generate_arr[index][string_position];
		}
		//WRITE TO TEMP
		for (string_position = 0; string_position < strlen(temp_str); string_position++) {
			fputc(temp_str[string_position], tempFile);
		}

		index++;
	}

	//clear multidimensional array
	clear_generate_arr();
}

// uses variable declared in code_generator.h to keep track of variable number
char* get_temp() {
	//creates temporary ID, eg: Temp1, Temp2, Temp3...
	//returns the next temporary ID string

	//clear variable for temp (global)
	int i = 0;
	for (i = 0; i < MAX_LEN_STR; i++) {
		str_temp_num[i] = '\0';
	}

	//print and increment for next iteration
	sprintf(str_temp_num, "Temp%d", temp_id_num);
	
	temp_id_num++;

	return str_temp_num;
}

//-------------MULTIDIMENSIONAL ARRAY FUNCTIONS--------------------------

//adds to generate_arr str array if spot available
bool add_to_generate_arr(char* str) {
	int i = 0;
	int available_index = 0;
	bool found = false;

	//find first available index
	while (i < MAX_NUM_OF_STR && !found) {
		if (!found && strlen(generate_arr[i]) == 0) {
			available_index = i;
			found = true;
		}

		i++;
	}

	//add str to the first available index
	strcpy(generate_arr[available_index], str);

	return found;
}


//clears the generate_arr to be used again
void clear_generate_arr() {
	int i = 0;
	int j = 0;
	for (i = 0; i < MAX_NUM_OF_STR; i++) {
		for (j = 0; j < MAX_LEN_STR; j++) {
			generate_arr[i][j] = '\0';
		}
	}
}

int get_generate_arr_size() {
	int i = 0;
	int empty_slot_count = 0;

	//count empty slots
	for (i = 0; i < MAX_NUM_OF_STR; i++) {
		if (generate_arr[i] == '\0') {
			empty_slot_count++;
		}
	}

	//calculate used spots from MAX - EMPTY
	return MAX_NUM_OF_STR - empty_slot_count;
}

void print_generate_arr() {
	int arr_size = get_generate_arr_size();
	int index = 0;
	bool another_string = true;

	while (index < arr_size && another_string) {
		printf("generate_arr[%d]:%s\n", index, generate_arr[index]);
		index++;

		if (generate_arr[index][0] == '\0') {
			another_string = false;
		}
	}
}

//-----------------SYMBOL TABLE-------------------

//print symbol table to console
void print_symbol_table() {
	int i = 0;
	int j = 0;
	bool more_records = true;

	printf("----Symbol Table----\n");
	while (more_records && i < MAX_SYM_TABLE_LEN) {
		if (strlen(symbol_table[i].id_name) == 0) {
			more_records = false;

			//indicate when empty
			if (i == 0) {
				printf("\nNo records in symbol table\n\n");
			}
		} else {
			printf("Record[%d]:\n\t\tid_name:", i);

			for (j = 0; j < strlen(symbol_table[i].id_name); j++) {
				printf("%c", symbol_table[i].id_name[j]);
			}
			printf("\n");
		}
		i++;
	}
	printf("\n");
}


//returns index of first available (from start) index position of symbol_table
//returns -1 if full
int first_available_index_symbol_table() {
	int i = 0;
	int index = -1;
	bool found = false;

	while (!found && i < MAX_SYM_TABLE_LEN) {
		if (strlen(symbol_table[i].id_name) == 0) {
			found = true;
			index = i;
		}

		i++;
	}

	return index;
}

void clear_exp_record_op_parameter(struct exp_record *clear_me) {
	int i = 0;

	struct exp_record *temp_ptr = clear_me;
	for (i = 0; i <= MAX_RECORD_STR_LEN; i++) {
		(*clear_me).op[i] = '\0';
	}
}