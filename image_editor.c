//Drugea Diana Ioana 313CA
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "loading_the_will_to_edit.h" //all functions

int main(void)
{
	picture_color p2;
	picture_grey p1;
	char com[250]; //command
	int loop = 1; // =1 -> program working, =0 program stopped
	int sel_x1 = 0, sel_y1 = 0, sel_x2 = 0, sel_y2 = 0; //selected coords
	char *token; //to see what the command is
	int load = 0; //1 image black&white loaded, 2 image rgb loaded
	int max_int = 0; //max value for pixels
	int pic_loaded = 0; //check if there was a picture loaded in the program
	while (loop == 1) {
		fgets(com, 250, stdin); //read command
		token = strtok(com, "\n "); //splits command in tokens
		//main function
		if (strcmp(token, "LOAD") == 0) {
			//gets filename
			token = strtok(NULL, "\n ");
			if (load_picture(&p1, &p2, token, &load, &max_int) == 1) {
				printf("Loaded %s\n", token);
				pic_loaded++;
			} else {
				load = 0;
				printf("Failed to load %s\n", token);
			}
			if (load == 1)
				select_all_grey(&p1, &sel_x1, &sel_y1, &sel_x2, &sel_y2);
			else if (load == 2)
				select_all_color(&p2, &sel_x1, &sel_y1, &sel_x2, &sel_y2);
		} else if (strcmp(token, "SELECT") == 0) {
			select_matrix(&p1, &p2, &sel_x1, &sel_y1, &sel_x2, &sel_y2, token,
						  load);
		} else if (strcmp(token, "ROTATE") == 0) {
			rotate(&p1, &p2, token, &sel_x1, &sel_x2, &sel_y1, &sel_y2, load);
		} else if (strcmp(token, "CROP") == 0) {
			if (load == 0) {
				printf("No image loaded\n");
			} else if (load == 1) {
				crop_grey(&p1, &sel_x1, &sel_x2, &sel_y1, &sel_y2);
				printf("Image cropped\n");
			} else if (load == 2) {
				crop_color(&p2, &sel_x1, &sel_x2, &sel_y1, &sel_y2);
				printf("Image cropped\n");
			}
		} else if (strcmp(token, "APPLY") == 0) {
			apply_main(&p2, sel_x1, sel_x2, sel_y1, sel_y2, load, token);
		} else if (strcmp(token, "SAVE") == 0) {
			save_matrix(&p2, &p1, load, token, max_int);
		} else if (strcmp(token, "EXIT") == 0) {
			exit_program(&p1, &p2, &load, &loop, pic_loaded);
		} else {
			printf("Invalid command\n");
		}
	}

	return 0;
}
