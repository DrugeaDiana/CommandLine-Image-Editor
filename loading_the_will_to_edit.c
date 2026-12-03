//Drugea Diana Ioana 313CA
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "loading_the_will_to_edit.h"
#include <ctype.h>

//functii basic//

void swap_ints(unsigned char *a, unsigned char *b)
{
	unsigned char temp = *a;
	*a = *b;
	*b = temp;
}

//LOAD functions

int load_picture(picture_grey *p1, picture_color *p2, char *file_name,
				 int *load, int *max_int)
{
	char type[10]; //gets the magic word
	long position; //where the cursor left in reading the file

	//free the space if a picture is already saved
	if (*load == 2)
		free_picture_color(p2);
	else if (*load == 1)
		free_picture_grey(p1);

	//open the file
	FILE *file;
	file = fopen(file_name, "rt");
	if (!file) {
		*load = 0;
		return 0;
	}

	//reads magic word
	fgets(type, 4, file);
	position = ftell(file);

	//check what type of picture is based on magic word + uses the specific
	//load function for ascii/binary
	if (type[1] == '1') {
		if (load_b_w(p1, file) == 1) {
			*load = 1;
			return 1;
		}
		*load = 0;
		return 0;
	} else if (type[1] == '2') {
		if (load_grey(p1, file, max_int) == 1) {
			*load = 1;
			return 1;
		}
		*load = 0;
		return 0;
	} else if (type[1] == '3') {
		if (load_colors(p2, file, max_int) == 1) {
			*load = 2;
			return 1;
		}
		*load = 0;
		return 0;
	} else if (type[1] == '4') {
		if (load_b_w_binary(p1, file, file_name, position) == 1) {
			*load = 1;
			return 1;
		}
		*load = 0;
		return 0;
	} else if (type[1] == '5') {
		if (load_grey_binary(p1, file, file_name, position, max_int) == 1) {
			*load = 1;
			return 1;
		}
		*load = 0;
		return 0;
	} else if (type[1] == '6') {
		if (load_colors_binary(p2, file, file_name, position, max_int) == 1) {
			*load = 2;
			return 1;
		}
		*load = 0;
		return 0;
	}

	return 0;
}

int load_b_w(picture_grey *p1, FILE *file)
{
	int width = 0, height = 0;
	char prompt[500];
	unsigned char **a;
	char c;

	//reads the comments between magic word and the matrix itself
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1); //puts the cursor behind the char that's not #
	fscanf(file, "%d", &width); //reads the collumns number
	fscanf(file, "%d", &height); //reads the rows number

	//checks for comments between widht & height and the matrix itself
	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	//alocating memory for the matrix
	a = malloc(height * sizeof(unsigned char *));
	if (!a)
		return 0;
	for (int i = 0; i < height; i++)
		a[i] = malloc(width * sizeof(unsigned char));

	//reads the matrix
	for (int i = 0; i < height; i++)
		for (int j = 0; j < width; j++)
			fscanf(file, "%hhu", &a[i][j]);

	//attributes the stuff read to the picture struct
	p1->height = height;
	p1->width = width;
	p1->picture = a;
	p1->start_height = 0;
	p1->start_width = 0;

	//close the file once we're done
	fclose(file);

	//load was succesful if we reached this point of the code
	return 1;
}

int load_grey(picture_grey *p1, FILE *file, int *max_int)
{
	int width = 0, height = 0;
	char prompt[500];
	unsigned char **a;
	char c;

	//read comments ((and yes, the code will continue to appear))
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	fscanf(file, "%d", &width); //reads the number of collumns
	fscanf(file, "%d", &height); //reads the number the rows

	//same good ol' comments
	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	fscanf(file, "%d", max_int);

	//so many comments, it feels like a social media
	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	//alocating memory for the
	a = malloc(height * sizeof(unsigned char *));
	if (!a)
		return 0;
	for (int i = 0; i < height; i++)
		a[i] = malloc(width * sizeof(unsigned char));

	//reading the matrix
	for (int i = 0; i < height; i++)
		for (int j = 0; j < width; j++)
			fscanf(file, "%hhu", &a[i][j]);

	//p1 now has values!!!
	p1->height = height;
	p1->width = width;
	p1->picture = a;
	p1->start_height = 0;
	p1->start_width = 0;

	//closing the file
	fclose(file);

	return 1;
}

void free_picture_grey(picture_grey *p1)
{
	//we cleaaaaaaaaaaaaaaaring
	for (int i = 0; i < p1->height; i++)
		free(p1->picture[i]);
	free(p1->picture);
}

void free_picture_color(picture_color *p2)
{
	//no ponies were harmed in this program ((now that it's done))
	for (int i = 0; i < p2->height; i++) {
		free(p2->picture_b[i]);
		free(p2->picture_g[i]);
		free(p2->picture_r[i]);
	}
	free(p2->picture_b);
	free(p2->picture_g);
	free(p2->picture_r);
}

int load_colors(picture_color *p2, FILE *file, int *max_int)
{
	int width = 0, height = 0;
	char prompt[500];
	unsigned char **r, **a, **g;
	char c;

	//comments again
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	fscanf(file, "%d", &width); //collumns number
	fscanf(file, "%d", &height); //rows number

	fgets(prompt, 500, file); //comments go brr
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);
	fscanf(file, "%d", max_int);
	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	//alocating the matrixes
	r = malloc(height * sizeof(unsigned char *));
	if (!r)
		return 0;
	for (int i = 0; i < height; i++)
		r[i] = malloc(width * sizeof(unsigned char));

	g = malloc(height * sizeof(unsigned char *));
	if (!g)
		return 0;
	for (int i = 0; i < height; i++)
		g[i] = malloc(width * sizeof(unsigned char));

	a = malloc(height * sizeof(unsigned char *));
	if (!a)
		return 0;
	for (int i = 0; i < height; i++)
		a[i] = malloc(width * sizeof(unsigned char));

	//we readin'
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			fscanf(file, "%hhu", &r[i][j]);
			fscanf(file, "%hhu", &a[i][j]);
			fscanf(file, "%hhu", &g[i][j]);
		}
	}
	//there goes the values
	p2->height = height;
	p2->width = width;
	p2->picture_r = r;
	p2->picture_b = a;
	p2->picture_g = g;
	p2->start_height = 0;
	p2->start_width = 0;
	fclose(file);
	return 1;
}

int load_b_w_binary(picture_grey *p1, FILE *file, char *file_name,
					long position)
{
	fclose(file); //goodbye ascii file
	file = fopen(file_name, "rb"); //welcome binary file
	if (!file) {
		fprintf(stdout, "Failed to load %s\n", file_name);
		return 0; //if opening the file failed
	}
	fseek(file, position, SEEK_SET); //where we start reading
	int width = 0, height = 0;
	char prompt[500];
	unsigned char **a;
	char c;

	//comments again
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	fscanf(file, "%d", &width);
	fscanf(file, "%d", &height);

	//comments
	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	//matrix allocated
	a = malloc(height * sizeof(unsigned char *));
	if (!a)
		return 0;
	for (int i = 0; i < height; i++)
		a[i] = malloc(width * sizeof(unsigned char));

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++)
			fread(&a[i][j], sizeof(unsigned char), 1, file);
	}

	p1->height = height;
	p1->width = width;
	p1->picture = a;
	p1->start_height = 0;
	p1->start_width = 0;
	fclose(file);

	return 1;
}

int load_grey_binary(picture_grey *p1, FILE *file, char *file_name,
					 long position, int *max_int)
{
	fclose(file);
	file = fopen(file_name, "rb");
	if (!file) {
		fprintf(stdout, "Failed to load %s\n", file_name);
		return 0;
	}
	fseek(file, position, SEEK_SET); //where we start reading
	int width = 0, height = 0;
	char prompt[500];
	unsigned char **a;

	//looks for strays comments
	char c;
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);
	//saves width and height
	fscanf(file, "%d", &width);
	fscanf(file, "%d", &height);

	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);
	fscanf(file, "%d", max_int);
	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	//allocates the memory for the matrix
	a = malloc(height * sizeof(unsigned char *));
	if (!a)
		return 0;
	for (int i = 0; i < height; i++)
		a[i] = malloc(width * sizeof(unsigned char));

	for (int i = 0; i < height; i++)
		for (int j = 0; j < width; j++)
			fread(&a[i][j], sizeof(unsigned char), 1, file);

	//saves stuff in p1
	p1->height = height;
	p1->width = width;
	p1->picture = a;
	p1->start_height = 0;
	p1->start_width = 0;
	fclose(file);
	return 1;
}

int load_colors_binary(picture_color *p2, FILE *file, char *file_name,
					   long position, int *max_int)
{
	fclose(file);
	file = fopen(file_name, "rb");
	if (!file) {
		fprintf(stdout, "Failed to load %s\n", file_name);
		return 0;
	}
	fseek(file, position, SEEK_SET); //where we start reading
	int width = 0, height = 0;
	char prompt[500];
	unsigned char **r, **a, **g;
	char c;

	//comments again
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);
	fscanf(file, "%d", &width);
	fscanf(file, "%d", &height);

	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);
	fscanf(file, "%d", max_int);
	fgets(prompt, 500, file);
	fread(&c, sizeof(char), 1, file);
	while (c == '#') {
		fgets(prompt, 500, file);
		fread(&c, sizeof(char), 1, file);
	}
	fseek(file, -1, 1);

	//this time is memory for 3!!! matrixes
	r = malloc(height * sizeof(unsigned char *));
	if (!r)
		return 0;
	for (int i = 0; i < height; i++)
		r[i] = malloc(width * sizeof(unsigned char));

	g = malloc(height * sizeof(unsigned char *));
	if (!g)
		return 0;
	for (int i = 0; i < height; i++)
		g[i] = malloc(width * sizeof(unsigned char));

	a = malloc(height * sizeof(unsigned char *));
	if (!a)
		return 0;
	for (int i = 0; i < height; i++)
		a[i] = malloc(width * sizeof(unsigned char));

	//and here we get the values
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			fread(&r[i][j], sizeof(unsigned char), 1, file);
			fread(&a[i][j], sizeof(unsigned char), 1, file);
			fread(&g[i][j], sizeof(unsigned char), 1, file);
		}
	}

	//and now p2 actually has stuff in it
	p2->height = height;
	p2->width = width;
	p2->picture_r = r;
	p2->picture_b = a;
	p2->picture_g = g;
	p2->start_height = 0;
	p2->start_width = 0;

	fclose(file);
	return 1;
}

//Select

void select_matrix(picture_grey *p1, picture_color *p2, int *sel_x1,
				   int *sel_y1, int *sel_x2, int *sel_y2, char *token,
				   int load)
{
	//main select function
	int sem;
	token = strtok(NULL, "\n ");
	if (token) {
		if (strcmp(token, "ALL") == 0) {
			if (load == 0) {
				printf("No image loaded\n");
			} else if (load == 1) {
				select_all_grey(p1, sel_x1, sel_y1, sel_x2, sel_y2);
				printf("Selected ALL\n");
			} else if (load == 2) {
				select_all_color(p2, sel_x1, sel_y1, sel_x2, sel_y2);
				printf("Selected ALL\n");
			}
		} else {
			if (load == 0) {
				printf("No image loaded\n");
			} else if (load == 1) {
				sem = select_grey(p1, sel_x1, sel_y1, sel_x2, sel_y2, token);
				if (sem == 0)
					printf("Invalid set of coordinates\n");
				else if (sem == -1)
					printf("Invalid command\n");
				else
					printf("Selected %d %d %d %d\n", *sel_y1, *sel_x1, *sel_y2,
						   *sel_x2);
			} else if (load == 2) {
				sem = select_color(p2, sel_x1, sel_y1, sel_x2, sel_y2, token);
				if (sem == 0)
					printf("Invalid set of coordinates\n");
				else if (sem == -1)
					printf("Invalid command\n");
				else
					printf("Selected %d %d %d %d\n", *sel_y1, *sel_x1, *sel_y2,
						   *sel_x2);
				}
		}
	} else {
		printf("Invalid command\n");
	}
}

void select_all_grey(picture_grey *p1, int *sel_x1, int *sel_y1, int *sel_x2,
					 int *sel_y2)
{
	//gets the values for the selection coordonates from p1
	*sel_x1 = 0;
	*sel_y1 = 0;
	*sel_x2 = p1->height;
	*sel_y2 = p1->width;
}

void select_all_color(picture_color *p2, int *sel_x1, int *sel_y1, int *sel_x2,
					  int *sel_y2)
{
	//gets the values from the selection coordonates from p2
	*sel_x1 = 0;
	*sel_y1 = 0;
	*sel_x2 = p2->height;
	*sel_y2 = p2->width;
}

int select_grey(picture_grey *p1, int *sel_x1, int *sel_y1, int *sel_x2,
				int *sel_y2, char *token)
{
	int x1, x2, y1, y2, n = 0;
	//checks the parameter of select, whether it's lower than 4 arguments
	//or if one of them has a letter in it
	while (n < 3) {
		if (token) {
			for (unsigned long i = 0; i < strlen(token); i++)
				if (isalpha(token[i]))
					return -1;
			if (n == 0)
				x1 = atoi(token);
			else if (n == 1)
				y1 = atoi(token);
			else if (n == 2)
				x2 = atoi(token);
			token = strtok(NULL, "\n ");
		} else {
			return -1;
		}
		n++;
	}
	if (token) {
		for (unsigned long i = 0; i < strlen(token); i++)
			if (isalpha(token[i]))
				return -1;
		y2 = atoi(token);
	} else {
		return -1;
	}

	//checks if pixels between the selection coords actually exist
	if (x1 == x2)
		return 0;
	if (y1 == y2)
		return 0;

	//swaps around so that x1 and y1 is the small value
	if (x1 > x2) {
		x1 = x2 + x1;
		x2 = x1 - x2;
		x1 = x1 - x2;
	}
	if (y1 > y2) {
		y1 = y2 + y1;
		y2 = y1 - y2;
		y1 = y1 - y2;
	}

	//checks if the pixels are actually in the picture
	if (x2 > p1->width)
		return 0;
	if (y2 > p1->height)
		return 0;
	if (x1 < 0)
		return 0;
	if (y1 < 0)
		return 0;

	//does the selection
	*sel_x1 = y1;
	*sel_y1 = x1;
	*sel_x2 = y2;
	*sel_y2 = x2;

	return 1;
}

int select_color(picture_color *p2, int *sel_x1, int *sel_y1, int *sel_x2,
				 int *sel_y2, char *token)
{
	int x1, x2, y1, y2, n = 0;
	//checks the parameter of select, whether it's lower than 4 arguments
	//or if one of them has a letter in it
	while (n < 3) {
		if (token) {
			for (unsigned long i = 0; i < strlen(token); i++)
				if (isalpha(token[i]))
					return -1;
			if (n == 0)
				x1 = atoi(token);
			else if (n == 1)
				y1 = atoi(token);
			else if (n == 2)
				x2 = atoi(token);
			token = strtok(NULL, "\n ");
		} else {
			return -1;
		}
		n++;
	}
	if (token) {
		for (unsigned long i = 0; i < strlen(token); i++)
			if (isalpha(token[i]))
				return -1;
		y2 = atoi(token);
	} else {
		return -1;
	}

	//checks if pixels between the selection coords actually exist
	if (x1 == x2)
		return 0;
	if (y1 == y2)
		return 0;

	//swaps around so that x1 and y1 is the small value
	if (x1 > x2) {
		x1 = x2 + x1;
		x2 = x1 - x2;
		x1 = x1 - x2;
	}
	if (y1 > y2) {
		y1 = y2 + y1;
		y2 = y1 - y2;
		y1 = y1 - y2;
	}

	//checks if the pixels are actually in the picture
	if (x2 > p2->width)
		return 0;
	if (y2 > p2->height)
		return 0;
	if (x1 < 0)
		return 0;
	if (y1 < 0)
		return 0;

	//does the selection
	*sel_x1 = y1;
	*sel_y1 = x1;
	*sel_x2 = y2;
	*sel_y2 = x2;
	return 1;
}

//Crop Functions

void crop_grey(picture_grey *p1, int *sel_x1, int *sel_x2, int *sel_y1,
			   int *sel_y2)
{
	int size_height, size_width;
	size_height = *sel_x2 - *sel_x1;
	size_width = *sel_y2 - *sel_y1;
	//allocates the new matrix
	unsigned char **matrix;
	matrix = malloc(size_height * sizeof(unsigned char *));
	if (!matrix)
		return;
	for (int i = 0; i < size_height; i++)
		matrix[i] = malloc(size_width * sizeof(unsigned char));

	//does a copy of the selected area
	int x = 0, y = 0;
	for (int i = *sel_x1; i < *sel_x2; i++) {
		for (int j = *sel_y1; j < *sel_y2; j++) {
			matrix[x][y] = p1->picture[i][j];
			y++;
		}
		y = 0;
		x++;
	}

	//free the old image loaded
	free_picture_grey(p1);
	//saves the new height/width values
	p1->height = size_height;
	p1->width = size_width;
	p1->picture = matrix;

	//sets the new selection to be SELECT ALL for the cropped matrix
	*sel_x1 = 0;
	*sel_y1 = 0;
	*sel_x2 = size_height;
	*sel_y2 = size_width;
}

void crop_color(picture_color *p2, int *sel_x1, int *sel_x2, int *sel_y1,
				int *sel_y2)
{
	int size_height, size_width;
	size_height = *sel_x2 - *sel_x1;
	size_width = *sel_y2 - *sel_y1;
	//allocates the new matrixes
	unsigned char **matrix_r, **matrix_a, **matrix_g;
	matrix_r = malloc(size_height * sizeof(unsigned char *));
	if (!matrix_r)
		return;
	for (int i = 0; i < size_height; i++)
		matrix_r[i] = malloc(size_width * sizeof(unsigned char));

	matrix_a = malloc(size_height * sizeof(unsigned char *));
	if (!matrix_a)
		return;
	for (int i = 0; i < size_height; i++)
		matrix_a[i] = malloc(size_width * sizeof(unsigned char));

	matrix_g = malloc(size_height * sizeof(unsigned char *));
	if (!matrix_g)
		return;
	for (int i = 0; i < size_height; i++)
		matrix_g[i] = malloc(size_width * sizeof(unsigned char));

	//does a copy of the selected area in all of the matrixes(r/g/b)
	int x = 0, y = 0;
	for (int i = *sel_x1; i < *sel_x2; i++) {
		for (int j = *sel_y1; j < *sel_y2; j++) {
			matrix_r[x][y] = p2->picture_r[i][j];
			matrix_a[x][y] = p2->picture_b[i][j];
			matrix_g[x][y] = p2->picture_g[i][j];
			y++;
		}
		y = 0;
		x++;
	}

	//free the old image loaded
	free_picture_color(p2);
	//saves the new height/width values
	p2->height = size_height;
	p2->width = size_width;
	p2->picture_r = matrix_r;
	p2->picture_b = matrix_a;
	p2->picture_g = matrix_g;

	//sets the new selection to be SELECT ALL for the cropped matrix
	*sel_x1 = 0;
	*sel_y1 = 0;
	*sel_x2 = size_height;
	*sel_y2 = size_width;
}

//Rotate

int rotate(picture_grey *p1, picture_color *p2, char *token, int *sel_x1,
		   int *sel_x2, int *sel_y1, int *sel_y2, int load)
{
	int angle, new_angle;
	if (load == 0) {
		printf("No image loaded\n");
		return 0;
	}
	token = strtok(NULL, "\n ");
	for (unsigned long i = 0; i < strlen(token); i++)
		if (isalpha(token[i])) {
			printf("Unsuported rotation angle\n");
			return 0;
		}
	angle = atoi(token); //the angle of rotation
	int rotate;
	char sem = 0; //1 if rotation happened, 0 if it didn't happen
	if (angle % 90 == 0 && angle <= 360 && angle >= -360) {
		if (angle < 0) {
			new_angle = 360 - (-1 * angle);
			rotate = new_angle / 90;
		} else {
			rotate = angle / 90;
		}
		if (load == 1) {
			if (*sel_x2 - *sel_x1 == *sel_y2 - *sel_y1) {
				if (angle == 360 || angle == -360 || angle == 0)
					sem = 1;
				for (int i = 0; i < rotate; i++) {
					rotate_90(p1, *sel_x1, *sel_x2, *sel_y1, *sel_y2);
					sem = 1;
				}
			} else if (*sel_x1 == 0 && *sel_y1 == 0 &&
					   *sel_x2 == p1->height && *sel_y2 == p1->width) {
				if (angle == 360 || angle == -360 || angle == 0)
					sem = 1;
				for (int i = 0; i < rotate; i++) {
					rotate_all_grey(p1);
					select_all_grey(p1, sel_x1, sel_y1, sel_x2, sel_y2);
					sem = 1;
				}
			} else {
				printf("The selection must be a square\n");
				return 0;
			}
		} else if (load == 2) {
			if (*sel_x2 - *sel_x1 == *sel_y2 - *sel_y1) {
				if (angle == 360 || angle == -360 || angle == 0)
					sem = 1;
				for (int i = 0; i < rotate; i++) {
					rotate_90_color(p2, *sel_x1, *sel_x2, *sel_y1, *sel_y2);
					sem = 1;
				}
			} else if (*sel_x1 == 0 && *sel_y1 == 0 && *sel_x2 == p2->height &&
						*sel_y2 == p2->width) {
				if (angle == 360 || angle == -360 || angle == 0)
					sem = 1;
				for (int i = 0; i < rotate; i++) {
					rotate_all_color(p2);
					select_all_color(p2, sel_x1, sel_y1, sel_x2, sel_y2);
					sem = 1;
				}
			} else {
				printf("The selection must be a square\n");
				return 0;
			}
		}
	}
	if (sem == 1) {
		printf("Rotated %d\n", angle);
		return 1;
	}
	printf("Unsupported rotation angle\n");
	return 0;
}

int rotate_90(picture_grey *p1, int sel_x1, int sel_x2, int sel_y1, int sel_y2)
{
	unsigned char **matrix;
	int size = sel_x2 - sel_x1;
	int x = 0, y = 0;
	unsigned char temp;
	//alocates a new matrix to copy the values of the p1 one
	matrix = malloc(size * sizeof(unsigned char *));
	if (!matrix)
		return 0;
	for (int i = 0; i < size; i++)
		matrix[i] = malloc(size * sizeof(unsigned char));

	for (int i = sel_x1; i < sel_x2; i++) {
		y = 0;
		for (int j = sel_y1; j < sel_y2; j++) {
			matrix[x][y] = p1->picture[i][j];
			y++;
		}
		x++;
	}

	//rotates the values in the auxiliar matrix
	for (int i = 0; i < size / 2; i++) {
		for (int  j = i; j < size - i - 1; j++) {
			temp = matrix[i][j];
			matrix[i][j] = matrix[size - 1 - j][i];
			matrix[size - 1 - j][i] = matrix[size - 1 - i][size - 1 - j];
			matrix[size - 1 - i][size - 1 - j] = matrix[j][size - 1 - i];
			matrix[j][size - 1 - i] = temp;
		}
	}

	//copies the values from the auxiliar matrix in the p1 matrix
	x = 0;
	for (int i = sel_x1; i < sel_x2; i++) {
		y = 0;
		for (int j = sel_y1; j < sel_y2; j++) {
			p1->picture[i][j] = matrix[x][y];
			y++;
		}
		x++;
	}
	//frees up the auxiliar matrix
	for (int i = 0; i < size; i++)
		free(matrix[i]);
	free(matrix);

	return 1;
}

int rotate_90_color(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
					int sel_y2)
{
	unsigned char **matrix_r, **matrix_b, **matrix_g;
	int size = sel_x2 - sel_x1;
	int x = 0, y = 0;
	unsigned char temp;
	//alocates 3 new matrixes to copy the values of the p2 one
	matrix_r = malloc(size * sizeof(unsigned char *));
	if (!matrix_r)
		return 0;
	for (int i = 0; i < size; i++)
		matrix_r[i] = malloc(size * sizeof(unsigned char));

	matrix_b = malloc(size * sizeof(unsigned char *));
	if (!matrix_b)
		return 0;
	for (int i = 0; i < size; i++)
		matrix_b[i] = malloc(size * sizeof(unsigned char));

	matrix_g = malloc(size * sizeof(unsigned char *));
	if (!matrix_g)
		return 0;
	for (int i = 0; i < size; i++)
		matrix_g[i] = malloc(size * sizeof(unsigned char));

	//rotates the values in the auxiliar matrix
	for (int i = sel_x1; i < sel_x2; i++) {
		y = 0;
		for (int j = sel_y1; j < sel_y2; j++) {
			matrix_r[x][y] = p2->picture_r[i][j];
			matrix_b[x][y] = p2->picture_b[i][j];
			matrix_g[x][y] = p2->picture_g[i][j];
			y++;
		}
		x++;
	}
	//copies the values from the auxiliar matrixes in the p2 matrixes
	for (int i = 0; i < size / 2; i++) {
		for (int  j = i; j < size - i - 1; j++) {
			temp = matrix_r[i][j];
			matrix_r[i][j] = matrix_r[size - 1 - j][i];
			matrix_r[size - 1 - j][i] = matrix_r[size - 1 - i][size - 1 - j];
			matrix_r[size - 1 - i][size - 1 - j] = matrix_r[j][size - 1 - i];
			matrix_r[j][size - 1 - i] = temp;
			temp = matrix_g[i][j];
			matrix_g[i][j] = matrix_g[size - 1 - j][i];
			matrix_g[size - 1 - j][i] = matrix_g[size - 1 - i][size - 1 - j];
			matrix_g[size - 1 - i][size - 1 - j] = matrix_g[j][size - 1 - i];
			matrix_g[j][size - 1 - i] = temp;
			temp = matrix_b[i][j];
			matrix_b[i][j] = matrix_b[size - 1 - j][i];
			matrix_b[size - 1 - j][i] = matrix_b[size - 1 - i][size - 1 - j];
			matrix_b[size - 1 - i][size - 1 - j] = matrix_b[j][size - 1 - i];
			matrix_b[j][size - 1 - i] = temp;
		}
	}

	x = 0;
	for (int i = sel_x1; i < sel_x2; i++) {
		y = 0;
		for (int j = sel_y1; j < sel_y2; j++) {
			p2->picture_r[i][j] = matrix_r[x][y];
			p2->picture_g[i][j] = matrix_g[x][y];
			p2->picture_b[i][j] = matrix_b[x][y];
			y++;
		}
		x++;
	}
	//frees up the auxiliar matrix
	for (int i = 0; i < size; i++) {
		free(matrix_r[i]);
		free(matrix_g[i]);
		free(matrix_b[i]);
	}
	free(matrix_r);
	free(matrix_g);
	free(matrix_b);
	return 1;
}

int rotate_all_grey(picture_grey *p1)
{
	unsigned char **matrix, **temp_pic;
	int height, width;

	height = p1->height;
	width = p1->width;
	//makes a copy of the matrix
	matrix = malloc(width * sizeof(unsigned char *));
	if (!matrix)
		return 0;
	for (int i = 0; i < width; i++)
		matrix[i] = malloc(height * sizeof(unsigned char));

	//copies the values of p1 in matrix already rotated
	for (int i = 0; i < height; i++)
		for (int j = 0; j < width; j++)
			matrix[j][height - 1 - i] = p1->picture[i][j];

	free_picture_grey(p1); //frees up the old picture

	//alocates memory for the rotated picture
	temp_pic = malloc(width * sizeof(unsigned char *));
	for (int i = 0; i < width; i++)
		temp_pic[i] = malloc(height * sizeof(unsigned char));

	p1->picture = temp_pic;

	//copies the values from matrix to picture
	for (int i = 0; i < width; i++)
		for (int j = 0; j < height; j++)
			p1->picture[i][j] = matrix[i][j];

	p1->width = height;
	p1->height = width;

	//frees up the matrixes
	for (int i = 0; i < width; i++)
		free(matrix[i]);
	free(matrix);
	return 1;
}

int rotate_all_color(picture_color *p2)
{
	unsigned char **matrix_r, **matrix_b, **matrix_g;
	unsigned char **temp_r, **temp_b, **temp_g;
	int height, width;
	height = p2->height;
	width = p2->width;
	//makes a copy of the matrixes in p2
	matrix_r = malloc(width * sizeof(unsigned char *));
	if (!matrix_r)
		return 0;
	for (int i = 0; i < width; i++)
		matrix_r[i] = malloc(height * sizeof(unsigned char));

	matrix_b = malloc(width * sizeof(unsigned char *));
	if (!matrix_b)
		return 0;
	for (int i = 0; i < width; i++)
		matrix_b[i] = malloc(height * sizeof(unsigned char));

	matrix_g = malloc(width * sizeof(unsigned char *));
	if (!matrix_g)
		return 0;
	for (int i = 0; i < width; i++)
		matrix_g[i] = malloc(height * sizeof(unsigned char));

	//copies the values of p2 in matrix already rotated
	for (int i = 0; i < height; i++)
		for (int j = 0; j < width; j++) {
			matrix_r[j][height - 1 - i] = p2->picture_r[i][j];
			matrix_b[j][height - 1 - i]  = p2->picture_b[i][j];
			matrix_g[j][height - 1 - i]  = p2->picture_g[i][j];
		}

	free_picture_color(p2);

	//alocates memory for the rotated picture
	temp_r = malloc(width * sizeof(unsigned char *));
	for (int i = 0; i < width; i++)
		temp_r[i] = malloc(height * sizeof(unsigned char));
	temp_b = malloc(width * sizeof(unsigned char *));
	for (int i = 0; i < width; i++)
		temp_b[i] = malloc(height * sizeof(unsigned char));
	temp_g = malloc(width * sizeof(unsigned char *));
	for (int i = 0; i < width; i++)
		temp_g[i] = malloc(height * sizeof(unsigned char));

	p2->picture_r = temp_r;
	p2->picture_b = temp_b;
	p2->picture_g = temp_g;
	//copies the values from matrix to picture
	for (int i = 0; i < width; i++) {
		for (int j = 0; j < height; j++) {
			p2->picture_r[i][j] = matrix_r[i][j];
			p2->picture_b[i][j] = matrix_b[i][j];
			p2->picture_g[i][j] = matrix_g[i][j];
		}
	}

	p2->width = height;
	p2->height = width;
	//frees up the memory used
	for (int i = 0; i < p2->height; i++) {
		free(matrix_r[i]);
		free(matrix_g[i]);
		free(matrix_b[i]);
	}
	free(matrix_r);
	free(matrix_g);
	free(matrix_b);

	return 1;
}

//Apply

void apply_main(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				int sel_y2, int load, char *token)
{
	if (load == 1) {
		token = strtok(NULL, "\n ");
		if (token)
			printf("Easy, Charlie Chaplin\n");
		else
			printf("Invalid command\n");
	} else if (load == 0) {
		printf("No image loaded\n");
	} else if (load == 2) {
		token = strtok(NULL, "\n ");
		if (token) {
			if (strcmp(token, "EDGE") == 0) {
				apply_edge(p2, sel_x1, sel_x2, sel_y1, sel_y2);
				printf("APPLY EDGE done\n");
			} else if (strcmp(token, "SHARPEN") == 0) {
				apply_sharpen(p2, sel_x1, sel_x2, sel_y1, sel_y2);
				printf("APPLY SHARPEN done\n");
			} else if (strcmp(token, "BLUR") == 0) {
				apply_blur(p2, sel_x1, sel_x2, sel_y1, sel_y2);
				printf("APPLY BLUR done\n");
			} else if (strcmp(token, "GAUSSIAN_BLUR") == 0) {
				apply_gaussy(p2, sel_x1, sel_x2, sel_y1, sel_y2);
				printf("APPLY GAUSSIAN_BLUR done\n");
			} else {
				printf("APPLY parameter invalid\n");
			}
		} else {
			printf("Invalid command\n");
		}
	}
}

void apply_edge(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				int sel_y2)
{
	double multiply = 1;
	double **r, **a, **g;
	int x1, x2, y1, y2;
	matrix_allocation(p2, &r, &a, &g);
	int multiplication_matrix[3][3] = { { -1, -1, -1 },
										{ -1, 8, -1 },
										{ -1, -1, -1 } };

	get_apply_coords(p2, &x1, &x2, &y1, &y2, sel_x1, sel_x2, sel_y1, sel_y2);
	apply_effect(p2, x1, x2, y1, y2, multiplication_matrix, &r, &g, &a,
				 multiply);
	for (int i = 0; i < p2->height; i++) {
		free(r[i]);
		free(g[i]);
		free(a[i]);
	}
	free(r);
	free(g);
	free(a);
}

void apply_blur(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				int sel_y2)
{
	double multiply = 0.11111;
	double **r, **a, **g;
	int x1, x2, y1, y2;
	matrix_allocation(p2, &r, &a, &g);
	int multiplication_matrix[3][3] = { { 1, 1, 1 },
										{ 1, 1, 1 },
										{ 1, 1, 1 } };

	get_apply_coords(p2, &x1, &x2, &y1, &y2, sel_x1, sel_x2, sel_y1, sel_y2);
	apply_effect(p2, x1, x2, y1, y2, multiplication_matrix, &r, &g, &a,
				 multiply);
	for (int i = 0; i < p2->height; i++) {
		free(r[i]);
		free(g[i]);
		free(a[i]);
	}
	free(r);
	free(g);
	free(a);
}

void apply_gaussy(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				  int sel_y2)
{
	double multiply = 0.0625;
	double **r, **a, **g;
	int x1, x2, y1, y2;
	matrix_allocation(p2, &r, &a, &g);
	int multiplication_matrix[3][3] = { { 1, 2, 1 },
										{ 2, 4, 2 },
										{ 1, 2, 1 } };

	get_apply_coords(p2, &x1, &x2, &y1, &y2, sel_x1, sel_x2, sel_y1, sel_y2);
	apply_effect(p2, x1, x2, y1, y2, multiplication_matrix, &r, &g, &a,
				 multiply);
	for (int i = 0; i < p2->height; i++) {
		free(r[i]);
		free(g[i]);
		free(a[i]);
	}
	free(r);
	free(g);
	free(a);
}

void matrix_allocation(picture_color *p2, double ***r, double ***a,
					   double ***g)
{
	//allocates the matrixes used for the apply function (so that's why
	//they're double)
	*r = malloc(p2->height * sizeof(double *));
	if (!*r)
		return;
	for (int i = 0; i < p2->height; i++)
		(*r)[i] = malloc(p2->width * sizeof(double));

	*g = malloc(p2->height * sizeof(double *));
	if (!(*g))
		return;
	for (int i = 0; i < p2->height; i++)
		(*g)[i] = malloc(p2->width * sizeof(double));

	(*a) = malloc(p2->height * sizeof(double *));
	if (!(*a))
		return;
	for (int i = 0; i < p2->height; i++)
		(*a)[i] = malloc(p2->width * sizeof(double));
}

void apply_sharpen(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				   int sel_y2)
{
	double multiply = 1;
	double **r, **a, **g;
	int x1, x2, y1, y2;
	int multiplication_matrix[3][3] = { { 0, -1, 0 },
										{ -1, 5, -1 },
										{ 0, -1, 0 } };
	matrix_allocation(p2, &r, &a, &g);
	get_apply_coords(p2, &x1, &x2, &y1, &y2, sel_x1, sel_x2, sel_y1, sel_y2);
	apply_effect(p2, x1, x2, y1, y2, multiplication_matrix, &r, &g, &a,
				 multiply);
	for (int i = 0; i < p2->height; i++) {
		free(r[i]);
		free(g[i]);
		free(a[i]);
	}
	free(r);
	free(g);
	free(a);
}

void get_apply_coords(picture_color *p2, int *x1, int *x2, int *y1, int *y2,
					  int sel_x1, int sel_x2, int sel_y1, int sel_y2)
{
	//gets coords for the apply function and checks if they selected a border
	//area or not to slightly modify the coords
	if (sel_x1 == 0)
		*x1 = sel_x1 + 1;
	else
		*x1 = sel_x1;

	if (sel_y1 == 0)
		*y1 = sel_y1 + 1;
	else
		*y1 = sel_y1;

	if (sel_x2 == p2->height)
		*x2 = sel_x2 - 1;
	else
		*x2 = sel_x2;

	if (sel_y2 == p2->width)
		*y2 = sel_y2 - 1;
	else
		*y2 = sel_y2;
}

void apply_effect(picture_color *p2, int x1, int x2, int y1, int y2,
				  int multiplication_matrix[3][3], double ***r, double ***g,
				  double ***a, double multiply)
{
	//the place where the magic for apply happens
	double sum_a, sum_r, sum_g;
	double result_matrix_a[3][3], result_matrix_g[3][3], result_matrix_r[3][3];
	int pixel_matrix_r[3][3], pixel_matrix_a[3][3], pixel_matrix_g[3][3];
	int x, y;
	//a lot of math to calculate apply with the whole "3x3 matrix" sum
	for (int i = x1; i < x2; i++) {
		for (int j = y1; j < y2; j++) {
			x = 0;
			for (int k = i - 1; k <= i + 1; k++) {
				y = 0;
				for (int l = j - 1; l <= j + 1; l++) {
					pixel_matrix_a[x][y] = p2->picture_b[k][l];
					pixel_matrix_g[x][y] = p2->picture_g[k][l];
					pixel_matrix_r[x][y] = p2->picture_r[k][l];
					y++;
				}
				x++;
			}
			sum_a = 0;
			sum_g = 0;
			sum_r = 0;
			for (int a = 0; a < 3; a++) {
				for (int b = 0; b < 3; b++) {
					result_matrix_a[a][b] = (double)pixel_matrix_a[a][b] *
											multiplication_matrix[a][b];
					result_matrix_g[a][b] = (double)pixel_matrix_g[a][b] *
											multiplication_matrix[a][b];
					result_matrix_r[a][b] = (double)pixel_matrix_r[a][b] *
											multiplication_matrix[a][b];
					sum_a = sum_a + result_matrix_a[a][b];
					sum_g = sum_g + result_matrix_g[a][b];
					sum_r = sum_r + result_matrix_r[a][b];
				}
			}
			(*r)[i][j] = sum_r * multiply;
			(*g)[i][j] = sum_g * multiply;
			(*a)[i][j] = sum_a * multiply;
		}
	}
	//attribuiting the matrixes where we did the math to the picture matrixes
	for (int i = x1; i < x2; i++) {
		for (int j = y1; j < y2; j++) {
			if ((*r)[i][j] < 0)
				p2->picture_r[i][j] = 0;
			else if ((*r)[i][j] > 255)
				p2->picture_r[i][j] = 255;
			else
				p2->picture_r[i][j] = (unsigned char)(*r)[i][j];

			if ((*a)[i][j] < 0)
				p2->picture_b[i][j] = 0;
			else if ((*a)[i][j] > 255)
				p2->picture_b[i][j] = 255;
			else
				p2->picture_b[i][j] = (unsigned char)(*a)[i][j];

			if ((*g)[i][j] < 0)
				p2->picture_g[i][j] = 0;
			else if ((*g)[i][j] > 255)
				p2->picture_g[i][j] = 255;
			else
				p2->picture_g[i][j] = (unsigned char)(*g)[i][j];
		}
	}
}

//Save

int save_matrix(picture_color *p2, picture_grey *p1, int load, char *token,
				int max_int)
{
	char *file_name;
	int ascii = 0;
	int nr = 0;
	if (load == 0) {
		printf("No image loaded\n");
		return 0;
	}
	//gets file_name and checks if it's saved in ascii or not
	token = strtok(NULL, "\n ");
	if (nr == 0)
		file_name = token;
	if (token) {
		token = strtok(NULL, "\n ");
		if (token)
			if (strcmp(token, "ascii") == 0)
				ascii = 1;
	}

	FILE *out = fopen(file_name, "wt"); //opens the file
	if (!out) {
		fprintf(stderr, "Cannot open %s\n", file_name);
		return 0;
	}

	//starts printing stuff in the file
	if (ascii == 1) {
		if (load == 1) {
			print_magicword(ascii, out, load, max_int);
			if (max_int == 0)
				fprintf(out, "\n%d %d\n", p1->width, p1->height);
			else
				fprintf(out, "\n%d %d\n%d\n",  p1->width, p1->height, max_int);
			print_matrix_grey(p1, out);
		} else {
			print_magicword(ascii, out, load, max_int);
			fprintf(out, "\n%d %d\n%d\n", p2->width, p2->height, max_int);
			print_matrix_color(p2, out);
		}
		fprintf(stdout, "Saved %s\n", file_name);
		fclose(out);
	} else if (ascii == 0) {
		fclose(out);
		FILE *out = fopen(file_name, "wb");
		if (!out) {
			fprintf(stderr, "Cannot open %s\n", file_name);
			return 0;
		}
		if (load == 1) {
			print_magicword(ascii, out, load, max_int);
			if (max_int == 0)
				fprintf(out, "\n%d %d\n", p1->width, p1->height);
			else
				fprintf(out, "\n%d %d\n%d\n",  p1->width, p1->height, max_int);
			print_matrix_binary_grey(p1, out);
		} else {
			print_magicword(ascii, out, load, max_int);
			fprintf(out, "\n%d %d\n%d\n", p2->width, p2->height, max_int);
			print_matrix_binary_color(p2, out);
		}
		fprintf(stdout, "Saved %s\n", file_name);
		fclose(out);
	}
	return 1;
}

void print_matrix_grey(picture_grey *p1, FILE *file)
{
	//prints the p1 in the file
	for (int i = 0; i < p1->height; i++) {
		for (int j = 0; j < p1->width; j++)
			fprintf(file, "%hhu ", p1->picture[i][j]);
		fprintf(file, "\n");
	}
}

void print_matrix_color(picture_color *p2, FILE *file)
{
	//prints the p2 in the file
	for (int i = 0; i < p2->height; i++) {
		for (int j = 0; j < p2->width; j++)
			fprintf(file, "%hhu %hhu %hhu ", p2->picture_r[i][j],
					p2->picture_b[i][j], p2->picture_g[i][j]);
		fprintf(file, "\n");
	}
}

void print_matrix_binary_grey(picture_grey *p1, FILE *file)
{
	//prints the p1 in the binary file
	for (int i = 0; i < p1->height; i++)
		for (int j = 0; j < p1->width; j++)
			fwrite(&p1->picture[i][j], sizeof(unsigned char), 1, file);
}

void print_matrix_binary_color(picture_color *p2, FILE *file)
{
	//prints the p2 in the binary file
	for (int i = 0; i < p2->height; i++)
		for (int j = 0; j < p2->width; j++) {
			fwrite(&p2->picture_r[i][j], sizeof(unsigned char), 1, file);
			fwrite(&p2->picture_b[i][j], sizeof(unsigned char), 1, file);
			fwrite(&p2->picture_g[i][j], sizeof(unsigned char), 1, file);
		}
}

void print_magicword(int ascii, FILE *file, int load, int max_int)
{
	//magic word right at the start of the file!
	if (ascii == 1) {
		if (load == 1) {
			if (max_int == 0)
				fprintf(file, "P1");
			else
				fprintf(file, "P2");
		} else {
			fprintf(file, "P3");
		}
	} else {
		if (load == 1) {
			if (max_int == 0)
				fprintf(file, "P4");
			else
				fprintf(file, "P5");
		} else {
			fprintf(file, "P6");
		}
	}
}

//Exit

void exit_program(picture_grey *p1, picture_color *p2, int *load, int *loop,
				  int pic_numb)
{
	if (*load == 0) {
		printf("No image loaded\n");
		//checks if there was any image loaded in the program
		if (pic_numb != 0)
			*loop = 0;
	} else {
		//basically closes the while loop in the main (loop = 0 -> program
		//is done)
		if (*load == 1)
			free_picture_grey(p1);
		else if (*load == 2)
			free_picture_color(p2);
		*loop = 0;
	}
}
