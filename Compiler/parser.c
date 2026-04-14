/*
* Daniel Nash (nas8662@pennwest.edu), Kevin Reisch (rei3819@pennwest.edu), Dave Guest (gue4713@pennwest.edu)
* Group 3
* CSC 460 - Language Translations
* Compiler - Parser, Assignment 3
*/

#include "parser.h"
#include "scanner.h"
#include "file_util.h" //we can either update to pass file parameters, or keep them global
#include "code_generator.h"

//consumes token from token buffer and returns if it matches the top of stack (production)
bool match(char* token_buffer, enum tokens TOS_token, enum tokens ending_token) {
	//printf("in match\n");
	enum tokens scanner_token;
	bool tokens_equal = false;

	//don't try to match if there is an error
	// comment tokens should always be ignored
	do {
		scanner_token = scanner(token_buffer, inFile, outFile, listFile, false);
	} while (scanner_token == COMMENT); 	

	// builds char buffer for "Statement:" in the outfile 
	strcat(statement_line, token_buffer);
	
	if (scanner_token == TOS_token) {
		printf("Expected Token: %s\t Actual Token: %s\n", string_tokens[TOS_token], token_buffer);
	
		//fprintf(outFile, "Expected Token: %s\t Actual Token: %s\n", string_tokens[TOS_token], token_buffer);
		tokens_equal = true;

	} else {
		//need to include line number for syntax error...global count in scanner.h
		printf("Expected Token: %s\t Actual Token: %s\n", string_tokens[TOS_token], token_buffer);
		//fprintf(outFile, "Expected Token: %s\t Actual Token: %s\n", string_tokens[TOS_token], token_buffer);
		fprintf(listFile, "Syntax error in line %d. Received: %s Expected: %s\n", listfile_line_count - 1, string_tokens[scanner_token], string_tokens[TOS_token]);
		syntax_error_count++;
		tokens_equal = false;
		
		//skip to next statement
		while(scanner_token != ending_token && next_token(token_buffer) != SCANEOF) {
			scanner_token = scanner(token_buffer, inFile, outFile, listFile, false);

			while (scanner_token == COMMENT) {
				scanner_token = scanner(token_buffer, inFile, outFile, listFile, false);
			}

			strcat(statement_line, token_buffer);


		}
	}

	return tokens_equal;
}

//nondestructive peak of next token in tokeen_buffer
enum tokens next_token(char* token_buffer) {
	enum tokens token;
	fpos_t start_position;
	fgetpos(inFile, &start_position);

	do {
		token = scanner(token_buffer, inFile, outFile, listFile, true);
	} while(token == COMMENT);

	fsetpos(inFile, &start_position);

	return token;
}

// <system goal> -> <program> SCANEOF
bool proc_system_goal(char* token_buffer) {
	bool success = false;
	syntax_error_count = 0;

	/*
	char testing[] = "firstRec";
	print_symbol_table();
	printf("\n");

	enter(testing);
	printf("lookup:%d\n", lookup(testing));
	print_symbol_table();
	printf("\n");

	strcpy(testing, "secRec");
	enter(testing);
	printf("lookup:%d\n", lookup(testing));
	print_symbol_table();
	printf("\n");

	strcpy(testing, get_temp());
	enter(testing);
	printf("lookup:%d\n", lookup(testing));
	print_symbol_table();
	printf("\n");
	*/




	//high level order, suggests not to skip if failed??
	success = proc_program(token_buffer);

	//print compilation complete statement
	fprintf(listFile, "\nCompilation Complete with: \n");

	success = match(token_buffer, SCANEOF, SCANEOF);
	
	action_routine_finish();

	// //print syntax error count
	// if(syntax_error_count == 1){
	// 	fprintf(listFile, "\n%d Syntax Error Detected", syntax_error_count);
	// }
	// else{
	// 	fprintf(listFile, "\n%d Syntax Errors Detected", syntax_error_count);
	// }

	return success;
}

//<program> -> BEGIN <statement list> END
bool proc_program(char* token_buffer) {
	action_routine_start();
	
	bool success = true;
	//high level order, suggests not to skip if failed??

	printf("\n");
	success = match(token_buffer, BEGIN, END);

	//end of statement, print output
	printf("\nStatement:\t%s\n\n", statement_line);
	//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
	clear_buffer(statement_line);

	success = proc_statement_list(token_buffer);

	if(success){
		success = match(token_buffer, END, EOF);
		printf("\nStatement:\t%s\n\n", statement_line);
		//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
	}
	clear_buffer(statement_line);

	return success;
}


//<statement list> -> <statement> {<statement list>}
bool proc_statement_list(char* token_buffer) {
	bool success = false;
	bool additional_statement;
	enum tokens token;
	enum tokens scanner_token;
	

	//LL(1) lookahead, peak at next token.
	do {
		success = proc_statement(token_buffer);

		switch (next_token(token_buffer)) {
			case ID:
			case READ:
			case WRITE:
			case IF:
			case WHILE:
				additional_statement = true;
				break;
			case ENDIF:
			case ENDWHILE:
			case END:
			case SCANEOF:
			case ELSE:
				additional_statement = false;
				break;
			default:
				//an error occurred if we get here
				printf("Expected Tokens: ID, READ, WRITE, IF, or WHILE \t Actual Token: %s\n", token_buffer);
				fprintf(listFile, "Syntax error in line %d. Received: %s Expected: Additional Statement or Statement Terminator\n", listfile_line_count - 1, string_tokens[next_token(token_buffer)]);
				
				//special error handling for statement list, try to find the next statement
				syntax_error_count++;
				additional_statement = true;
				token = next_token(token_buffer);

				while(token != ID && token != READ && token != WRITE && token != IF && token != WHILE && additional_statement == true) {
					do {
						scanner_token = scanner(token_buffer, inFile, outFile, listFile, false);
					} while(scanner_token == COMMENT);

					if (token != ID && token != READ && token != WRITE && token != IF && token != WHILE) {
						//prevents adding next statement
						strcat(statement_line, token_buffer);
					}
					
					token = next_token(token_buffer);


					if(token == ENDIF || token == ENDWHILE || token == END || token == SCANEOF) {
						additional_statement = false;
					}
				}

				//must print to outFile for errors that are not handled by match()
				printf("\nStatement:\t%s\n\n", statement_line);
				//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
				clear_buffer(statement_line);

				break;
			}
	} while(additional_statement);

	return success;
}

/*
<statement> -> ID := <expression>;
<statement> -> READ ( <id list> );
<statement> -> WRITE ( <expr list> );
<statement> -> IF ( <condition> ) THEN <StatementList> <IFTail>
<statement> -> WHILE ( <condition> ) {<StatementList>} ENDWHILE
*/
bool proc_statement(char* token_buffer) {
	bool success = true;
	enum tokens temp_token; //used in WHILE case for optional statement_list
	struct exp_record target, source; 
	struct exp_record temp_rec;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&target);
	clear_exp_record_op_parameter(&source);
	clear_exp_record_op_parameter(&temp_rec);


	//look for the start of a statement, ID READ WRITE IF WHILE
	switch (next_token(token_buffer)) {
		case ID:
			target = proc_ident(token_buffer);

			if(success){
				success = match(token_buffer, ASSIGNOP, SEMICOLON);
			}
			
			if(success) {
				success = proc_expression(token_buffer, &source);
			}

			if(success){
				action_routine_assign(target, source);
			}
			
			if(success){
				success = match(token_buffer, SEMICOLON, SEMICOLON);
			}
			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);

			break;

		case READ:
			success = match(token_buffer, READ, SEMICOLON);
			
			if(success){
				success = match(token_buffer, LPAREN, SEMICOLON);
			}
			if(success){
				success = proc_id_list(token_buffer);
			}
			if(success){
				success = match(token_buffer, RPAREN, SEMICOLON);
			}
			if(success){
				success = match(token_buffer, SEMICOLON, SEMICOLON);
			}
			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);
			break;

		case WRITE:
			success = match(token_buffer, WRITE, SEMICOLON);
			if(success){
				success = match(token_buffer, LPAREN, SEMICOLON);
			}
			if(success){
				success = proc_expr_list(token_buffer);
			}
			if(success){
				success = match(token_buffer, RPAREN, SEMICOLON);
			}
			if(success){
				success = match(token_buffer, SEMICOLON, SEMICOLON);
			}
			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);
			break;

		case IF:
			success = match(token_buffer, IF, THEN);
			if(success){
				success = match(token_buffer, LPAREN, THEN);
			}
			if(success){
				temp_rec = proc_condition(token_buffer);
			}
			if(success){
				success = match(token_buffer, RPAREN, THEN);
				fprintf(tempFile,"if (%s)\n{\n", temp_rec.op);
			}
			if(success){
				success = match(token_buffer, THEN, THEN);
			}
			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);

			success = proc_statement_list(token_buffer);
			success = proc_if_tail(token_buffer);

			break;

		case WHILE:
			success = match(token_buffer, WHILE, RPAREN);

			if(success){
				success = match(token_buffer, LPAREN, RPAREN);
			}
			if(success){
				temp_rec = proc_condition(token_buffer);
				fprintf(tempFile, "while (%s)\n{\n", temp_rec.op);
			}
			if(success){
				success = match(token_buffer, RPAREN, RPAREN);
			}
			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);

			temp_token = next_token(token_buffer);
			if (
				temp_token == ID ||
				temp_token == READ ||
				temp_token == WRITE ||
				temp_token == IF ||
				temp_token == WHILE
				)
			{
				success = proc_statement_list(token_buffer); //Optional statement list call
			}
			success = match(token_buffer, ENDWHILE, ENDWHILE);
			fprintf(tempFile, "}\n");

			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);
			break;

		case ERROR:
			//printf("nextToken: %s\n",string_tokens[next_token(token_buffer)]); 
			//printf("in case ERROR proc_statement\n"); 
			success = false;
			break;

		default:
			//printf("in case DEFAULT proc_statement\n"); 
			//handle_syntax_error(token_buffer); 
			success = false;
			break;
	}

	return success;
}

/*
<IFTail> -> ELSE <StatementList> ENDIF
<IFTail> -> ENDIF
*/
bool proc_if_tail(char* token_buffer) {
	bool success = true;

	switch (next_token(token_buffer)) {
		case ELSE:
			success = match(token_buffer, ELSE, ELSE);
			if (success) {
				//end if body and start else body
				fprintf(tempFile, "}\nelse\n{\n");
			}

			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);

			success = proc_statement_list(token_buffer);

			success = match(token_buffer, ENDIF, ENDIF);
			if (success) {
				//end else body
				fprintf(tempFile, "}\n");
			}

			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);
			break;
		case ENDIF:
			success = match(token_buffer, ENDIF, ENDIF);
			if (success) {
				//end if body
				fprintf(tempFile, "}\n");
			}

			printf("\nStatement:\t%s\n\n", statement_line);
			//fprintf(outFile, "\nStatement:\t%s\n\n", statement_line);
			clear_buffer(statement_line);
			break;
		default:
			success = false;
			break;
	}

	return success;
}

// <id list> -> ID {,<id list> }
bool proc_id_list(char* token_buffer) {
	bool success = false;
	struct exp_record id;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&id);


	if (next_token(token_buffer) == ID) {
		success = true;
		id = proc_ident(token_buffer);

		if(success){
			action_routine_read_id(id);
		}
		
		while (next_token(token_buffer) == COMMA && next_token(token_buffer) != EOF && success) {
			success = match(token_buffer, COMMA, SEMICOLON);
			if(success){
				id = proc_ident(token_buffer);
			}
			if(success){
				action_routine_read_id(id);
			}
		}
	} else {
		success = false;
	}

	return success;
}

// <expr list> -> <expression> {, <expr list>}
bool proc_expr_list(char* token_buffer) {
	bool success;
	struct exp_record id;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&id);

	success = proc_expression(token_buffer, &id);
	if(success){
		action_routine_write_expr(id);
	}

	while (next_token(token_buffer) == COMMA && success) {
		success = match(token_buffer, COMMA, SEMICOLON);
		if(success){
			success = proc_expression(token_buffer, &id);
		}
		if(success){
			action_routine_write_expr(id);
		}
	}

	return success;
}

// <expression> -> <term> {<add op> <term>}
bool proc_expression(char* token_buffer, struct exp_record * result) {
	bool success;
	struct exp_record left_operand, right_operand;
	struct op_record op;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&left_operand);
	clear_exp_record_op_parameter(&right_operand);

	success = proc_term(token_buffer, &left_operand);

	// check if look ahead is an add op
	while ((next_token(token_buffer) == PLUSOP || next_token(token_buffer) == MINUSOP) && success) {
		if (next_token(token_buffer) == PLUSOP) {
			success = match(token_buffer, PLUSOP, SEMICOLON);
			if(success){
				strcpy(op.op, "+");
			}
		} else {
			success = match(token_buffer, MINUSOP, SEMICOLON);
			if(success){
				strcpy(op.op, "-");
			}
		}

		if(success){
			success = proc_term(token_buffer, &right_operand);
		}
		if(success){
			left_operand = action_routine_gen_infix(left_operand, right_operand, op);
		}
	}

	*result = left_operand;

	return success;
}

// <term> -> <factor> {<mult op> <factor>}
bool proc_term(char* token_buffer, struct exp_record * operand) {
	bool success;
	struct exp_record left_operand, right_operand;
	struct op_record op;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&left_operand);
	clear_exp_record_op_parameter(&right_operand);

	success = proc_factor(token_buffer, &left_operand);

	while ((next_token(token_buffer) == MULTOP || next_token(token_buffer) == DIVOP) && success){
		if (next_token(token_buffer) == MULTOP) {
			success = match(token_buffer, MULTOP, SEMICOLON);
			if(success){
				strcpy(op.op, "*");
			}
		} else {
			success = match(token_buffer, DIVOP, SEMICOLON);
			if(success){
				strcpy(op.op, "/");
			}
		}
		
		if(success){
			success = proc_factor(token_buffer, &right_operand);
		}
		if(success){
			left_operand = action_routine_gen_infix(left_operand, right_operand, op);
		}
	}

	*operand = left_operand;

	return success;
}

/*
<factor> -> ( <expression> )
<factor> -> - <factor>
<factor> -> ID
<factor> -> INTLITERAL
*/
bool proc_factor(char* token_buffer, struct exp_record * operand) {
	bool success = true;
	enum tokens scanner_token;
	struct exp_record t;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&t);

	switch (next_token(token_buffer)) {
		case LPAREN:
			success = match(token_buffer, LPAREN, SEMICOLON);
			if(success){
				success = proc_expression(token_buffer, &t);
				if(success){
					*operand = t;
				}
			}
			if(success){
				success = match(token_buffer, RPAREN, SEMICOLON);
			}
			break;
		case MINUSOP:
			success = match(token_buffer, MINUSOP, SEMICOLON);
			if(success){
				success = proc_factor(token_buffer, &t);
				if(success){
					strcpy(t.op, strcat("-", t.op));		//sus
					*operand = t;
				}
			}
			break;
		case ID:
			*operand = proc_ident(token_buffer);
			break;
		case INTLITERAL:
			success = match(token_buffer, INTLITERAL, SEMICOLON);
			if(success){
				*operand = action_routine_process_literal(token_buffer);
			}
			break;
		default:
			break;
	}

	return success;
}

/*
<add op> -> +
<add op> -> -
*/
bool proc_add_op(char* token_buffer, struct op_record * op) {
	bool success = true;

	switch (next_token(token_buffer)) {
		case PLUSOP:
			success = match(token_buffer, PLUSOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		case MINUSOP:
			success = match(token_buffer, MINUSOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		default:
			success = false;
			break;
	}

	return success;
}

/*
<mult op> -> *
<mult op> -> /
*/
bool proc_mult_op(char* token_buffer, struct op_record * op) {
	bool success = true;

	switch (next_token(token_buffer)) {
		case MULTOP:
			success = match(token_buffer, MULTOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		case DIVOP:
			success = match(token_buffer, DIVOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		default:
			success = false;
			break;
	}

	return success;
}

/*
<condition> -> <addition> {<rel op> <addition>}
*/
struct exp_record proc_condition(char* token_buffer) {
	bool success = false;
	struct exp_record left_operand, right_operand;
	struct op_record op;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&left_operand);
	clear_exp_record_op_parameter(&right_operand);

	success = proc_addition(token_buffer, &left_operand);

	enum tokens next_token_is = next_token(token_buffer);
	bool next_token_is_relational =
		next_token_is == LESSOP ||
		next_token_is == LESSEQUALOP ||
		next_token_is == GREATEROP ||
		next_token_is == GREATEREQUALOP ||
		next_token_is == EQUALOP ||
		next_token_is == NOTEQUALOP;

	while (next_token_is_relational && success) {
		success = proc_rel_op(token_buffer, &op);
		
		if(success){
			success = proc_addition(token_buffer, &right_operand);
		}
		if(success){
			left_operand = action_routine_gen_infix(left_operand, right_operand, op);
		}

		//update variables
		next_token_is = next_token(token_buffer);
		next_token_is_relational =
			next_token_is == LESSOP ||
			next_token_is == LESSEQUALOP ||
			next_token_is == GREATEROP ||
			next_token_is == GREATEREQUALOP ||
			next_token_is == EQUALOP ||
			next_token_is == NOTEQUALOP;
	}

	return left_operand;
}

// <addition> -> <multiplication> {<add op> <multiplication>}
bool proc_addition(char* token_buffer, struct exp_record * operand) {
	bool success = false;
	struct exp_record left_operand, right_operand;
	struct op_record op;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&left_operand);
	clear_exp_record_op_parameter(&right_operand);

	success = proc_multiplication(token_buffer, &left_operand);

	enum tokens next_token_is = next_token(token_buffer);

	while ((next_token_is == PLUSOP || next_token_is == MINUSOP) && success) {
		success = proc_add_op(token_buffer, &op);
		if(success){
			success = proc_multiplication(token_buffer, &right_operand);
			next_token_is = next_token(token_buffer);
		}
		if(success){
			left_operand = action_routine_gen_infix(left_operand, right_operand, op);
		}
	}

	*operand = left_operand;

	return success;
}

// <multiplication> -> <unary> { <mult op> <unary>}
bool proc_multiplication(char* token_buffer, struct exp_record * operand) {
	bool success = false;
	struct exp_record left_operand, right_operand;

	//clear op parameter (to '/0') so string functions work correctly
	clear_exp_record_op_parameter(&left_operand);
	clear_exp_record_op_parameter(&right_operand);


	struct op_record op;

	success = proc_unary(token_buffer, &left_operand);

	enum tokens next_token_is = next_token(token_buffer);

	while ((next_token_is == MULTOP || next_token_is == DIVOP) && success) {
		success = proc_mult_op(token_buffer, &op);
		
		if(success){
			success = proc_unary(token_buffer, &right_operand);

			next_token_is = next_token(token_buffer);
		}
		if(success){
			left_operand = action_routine_gen_infix(left_operand, right_operand, op);
		}
	}

	*operand = left_operand;

	return success;
}

/*
<unary> -> ! <unary>
<unary> -> - <unary>
<unary> -> <lprimary>
*/
bool proc_unary(char* token_buffer, struct exp_record * operand) {
	bool success = true;
	enum tokens next_token_is;
	bool next_token_is_lprimary;
	struct exp_record t = *operand;

	//consume the !/- unary operators and recursive calls
	next_token_is = next_token(token_buffer);

	while ((next_token_is == NOTOP || next_token_is == MINUSOP) && success) {
		if (next_token_is == NOTOP) {
			success = match(token_buffer, NOTOP, RPAREN);

			if(success){
				printf("before !\n");
				printf("before t.op is:%s\n", t.op);
				///// strcpy(t.op, strcat("!", t.op));
				strcat(t.op, "!");
				printf("after t.op is:%s\n", t.op);
				printf("Completed strcpy\n");
			}
		} else {
			success = match(token_buffer, MINUSOP, RPAREN);

			if(success){
				printf("before -\n");
				printf("before t.op is:%s\n", t.op);
				///// strcpy(t.op, strcat("-", t.op));
				strcat(t.op, "-");
				printf("after t.op is:%s\n", t.op);
				printf("Completed strcpy\n");
			}
		}
		if(success){
			*operand = t;
		}
		printf("Next token is:[]\n");

		next_token_is = next_token(token_buffer);
	}
	printf("\nexited the while loop!\n");

	//update values
	next_token_is = next_token(token_buffer);
	next_token_is_lprimary =
		next_token_is == INTLITERAL ||
		next_token_is == ID ||
		next_token_is == LPAREN ||
		next_token_is == FALSEOP ||
		next_token_is == TRUEOP ||
		next_token_is == NULLOP;


	//all unary operators reach lprimary call, but must ensure not error
	if (next_token_is_lprimary && success) {
		struct exp_record tt = proc_lprimary(token_buffer);
		strcat(t.op, tt.op);
		*operand = t;
	} else {
		success = false;
	}

	return success;
}

/*
<lprimary> -> INTLITERAL
<lprimary> -> ID
<lprimary -> ( <condition>)
<lprimary> -> FALSEOP
<lprimary> -> TRUEOP
<lprimary> -> NULLOP
*/
struct exp_record proc_lprimary(char* token_buffer) {
	bool success = true;
	struct exp_record operand;

	//clear exp_record.op before use for string functions
	int i = 0;
	for (i = 0; i <= MAX_RECORD_STR_LEN; i++) {
		operand.op[i] = '\0';
	}

	switch(next_token(token_buffer)) {
		case INTLITERAL:
			success = match(token_buffer, INTLITERAL, RPAREN);
			if(success){
				operand = action_routine_process_literal(token_buffer);
			}
			break;
		case ID:
			operand = proc_ident(token_buffer);
			break;
		case LPAREN:
			success = match(token_buffer, LPAREN, RPAREN);
			if(success){
				operand = proc_condition(token_buffer);
			}
			if(success){
				success = match(token_buffer, RPAREN, RPAREN);
			}
			break;
		case FALSEOP:
			success = match(token_buffer, FALSEOP, RPAREN);
			if(success){
				action_routine_process_literal(token_buffer);
			}
			break;
		case TRUEOP:
			success = match(token_buffer, TRUEOP, RPAREN);
			if(success){
				action_routine_process_literal(token_buffer);
			}
			break;
		case NULLOP:
			success = match(token_buffer, NULLOP, RPAREN);
			if(success){
				action_routine_process_literal(token_buffer);
			}
			break;
		default:
			success = false;
			break;
	}

	return operand;
}

/*
<RelOp> -><
<RelOp> -> <=
<RelOp> -> >
<RelOp> -> >=
<RelOP> -> =
<RelOp> -> <>
*/
bool proc_rel_op(char* token_buffer, struct op_record * op) {
	bool success = true;

	switch (next_token(token_buffer)) {
		case LESSOP:
			success = match(token_buffer, LESSOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		case LESSEQUALOP:
			success = match(token_buffer, LESSEQUALOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		case GREATEROP:
			success = match(token_buffer, GREATEROP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		case GREATEREQUALOP:
			success = match(token_buffer, GREATEREQUALOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		case EQUALOP:
			success = match(token_buffer, EQUALOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		case NOTEQUALOP:
			success = match(token_buffer, NOTEQUALOP, RPAREN);
			if(success){
				*op = action_routine_process_op(token_buffer);
			}
			break;
		default:
			success = false;
			break;
	}

	return success;
}

//<ident> –> ID #process_id
struct exp_record proc_ident(char* token_buffer){
	bool success = true;
	struct exp_record t;
	clear_exp_record_op_parameter(&t);

	//clear exp_record.op before use for string functions
	int i = 0;
	for (i = 0; i <= MAX_RECORD_STR_LEN; i++) {
		t.op[i] = '\0';
	}

	success = match(token_buffer, ID, SEMICOLON);
	t = action_routine_process_id(token_buffer);

	return t;
}
