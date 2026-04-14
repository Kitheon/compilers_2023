/*
* Daniel Nash (nas8662@pennwest.edu), Kevin Reisch (rei3819@pennwest.edu), Dave Guest (gue4713@pennwest.edu)
* Group 3
* CSC 460 - Language Translations
* Compiler - Parser, Assignment 3
*/

#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "scanner.h"
#include "code_generator.h"

#define MAX_CHAR_BUF_SIZE 250
char statement_line[MAX_CHAR_BUF_SIZE];
int syntax_error_count;
enum tokens ending_token;

bool match(char*, enum tokens, enum tokens);
enum tokens next_token(char *);
void handle_syntax_error(char *, enum tokens);

//left hand side procedure functions
bool proc_system_goal(char*);
bool proc_program(char*);
bool proc_program(char*);
bool proc_statement_list(char*);
bool proc_statement(char*);
bool proc_if_tail(char*);
bool proc_id_list(char*);
bool proc_expr_list(char*);
bool proc_expression(char*, struct exp_record*);
bool proc_term(char*, struct exp_record*);
bool proc_factor(char*, struct exp_record*);
bool proc_add_op(char*, struct op_record*);
bool proc_mult_op(char*, struct op_record*);
struct exp_record proc_condition(char*);
bool proc_addition(char*, struct exp_record*);
bool proc_multiplication(char*, struct exp_record*);
bool proc_unary(char*, struct exp_record*);
struct exp_record proc_lprimary(char*);
bool proc_rel_op(char*, struct op_record*);
struct exp_record proc_ident(char*);


#endif
