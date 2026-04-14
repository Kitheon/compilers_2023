/*
* Daniel Nash (nas8662@pennwest.edu), Kevin Reisch (rei3819@pennwest.edu), Dave Guest (gue4713@pennwest.edu)
* Group 3
* CSC 460 - Language Translations
* Compiler - Parser, Assignment 3
*/

#include "file_util.h"
#include "scanner.h"
#include "parser.h"

int main(int argc, char* argv[]) {
	int status = fileOpen(argc, argv);
	enum tokens token;
	char token_buffer[MAX_TOKEN_ARR_SIZE];

	if (status == 1) {
		start_up(inFile, listFile); //moved to first action routine

		proc_system_goal(token_buffer);

		wrap_up(listFile);



		//-----For parser assignment only-- append tempfile contents to end of output file---
		/*
		For now print a message to Temp which will be appended to the output file
		i.e. "The Temp.". 
		Comment out the deletion of the Temp file at this time.
		*/

		// fputs("TEMP FILE APPENDED", tempFile);
		// fclose(tempFile);
		// tempFile = fopen(tempFileName, "r");
		// char temp_char = fgetc(tempFile);
		// printf("here\n");
		// while (temp_char != EOF) {
		// 	fputc(temp_char, outFile);	
		// 	temp_char = fgetc(tempFile);
		// }



		fileClose();

		//delete temporary file
		// if(remove(tempFileName) == 0) {
		// 	printf("Temporary File Deleted\n");	
		// }
		// else {
		// 	printf("Error in deleting temporary file.\n");
		// }


	}
		
	return 1;
}
