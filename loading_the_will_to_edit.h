#ifndef __LOADING_THE_WILL_TO_EDIT_H__
#define __LOADING_THE_WILL_TO_EDIT_H__
//Drugea Diana Ioana 313CA
//Structs

//Picture_grey = Black & White/Greyscale pictures
typedef struct {
	int start_width;
	int start_height;
	int width;
	int height;
	unsigned char **picture;
} picture_grey;

//Picture_color = Colored pictures
typedef struct {
	int start_width;
	int start_height;
	int width;
	int height;
	unsigned char **picture_r;
	unsigned char **picture_g;
	unsigned char **picture_b;
}  picture_color;

//small functions to swap chars
void swap_ints(unsigned char *a, unsigned char *b);

//LOAD FUNCTIONS

int load_picture(picture_grey *p1, picture_color *p2, char *file_name,
				 int *load, int *max_int);

int load_b_w(picture_grey *p1, FILE *file);

int load_grey(picture_grey *p1, FILE *file, int *max_int);

int load_colors(picture_color *p2, FILE *file,  int *max_int);

void free_picture_grey(picture_grey *p1);

void free_picture_color(picture_color *p2);

int load_colors_binary(picture_color *p2, FILE *file, char *file_name,
					   long position, int *max_int);

int load_grey_binary(picture_grey *p1, FILE *file, char *file_name,
					 long position, int *max_int);

int load_b_w_binary(picture_grey *p1, FILE *file, char *file_name,
					long position);

//SELECT FUNCTIONS

void select_matrix(picture_grey *p1, picture_color *p2, int *sel_x1,
				   int *sel_y1, int *sel_x2, int *sel_y2, char *token,
				   int load);

void select_all_grey(picture_grey *p1, int *sel_x1, int *sel_y1,
					 int *sel_x2, int *sel_y2);

void select_all_color(picture_color *p2, int *sel_x1, int *sel_y1,
					  int *sel_x2, int *sel_y2);

int select_grey(picture_grey *p1, int *sel_x1, int *sel_y1, int *sel_x2,
				int *sel_y2, char *token);

int select_color(picture_color *p2, int *sel_x1, int *sel_y1, int *sel_x2,
				 int *sel_y2, char *token);

//CROP FUNCTIONS

void crop_grey(picture_grey *p1, int *sel_x1, int *sel_x2, int *sel_y1,
			   int *sel_y2);

void crop_color(picture_color *p2, int *sel_x1, int *sel_x2, int *sel_y1,
				int *sel_y2);

//ROTATE FUNCTIONS

int rotate(picture_grey *p1, picture_color *p2, char *token, int *sel_x1,
		   int *sel_x2, int *sel_y1, int *sel_y2, int load);

int rotate_90(picture_grey *p1, int sel_x1, int sel_x2, int sel_y1,
			  int sel_y2);

int rotate_90_color(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
					int sel_y2);

int rotate_all_grey(picture_grey *p1);

int rotate_all_color(picture_color *p2);

//APPLY FUNCTIONS

void apply_main(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				int sel_y2, int load, char *token);

void apply_edge(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				int sel_y2);

void get_apply_coords(picture_color *p2, int *x1, int *x2, int *y1,
					  int *y2, int sel_x1, int sel_x2, int sel_y1, int sel_y2);

void apply_effect(picture_color *p2, int x1, int x2, int y1, int y2,
				  int multiplication_matrix[3][3], double ***r,
				  double ***g, double ***a, double multiply);

void apply_sharpen(picture_color *p2, int sel_x1, int sel_x2,
				   int sel_y1, int sel_y2);

void matrix_allocation(picture_color *p2, double ***r, double ***a,
					   double ***g);

void apply_blur(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				int sel_y2);

void apply_gaussy(picture_color *p2, int sel_x1, int sel_x2, int sel_y1,
				  int sel_y2);

//SAVE FUNCTIONS

int save_matrix(picture_color *p2, picture_grey *p1, int load, char *token,
				int max_int);

void print_matrix_color(picture_color *p2, FILE *file);

void print_matrix_binary_grey(picture_grey *p1, FILE *file);

void print_matrix_binary_color(picture_color *p2, FILE *file);

void print_magicword(int ascii, FILE *file, int load, int max_int);

void print_matrix_grey(picture_grey *p1, FILE *file);

void exit_program(picture_grey *p1, picture_color *p2, int *load, int *loop,
				  int pic_numb);

#endif
