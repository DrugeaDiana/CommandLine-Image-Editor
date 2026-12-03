# Command Line Image Editor

The program uses two different structs:
- picture_grey is the one that saves the black and white pictures in the memory 
- picture_color saves the rgb pictures in the memory.
They have a similar structure, except that _color has 3 matrix for every color (red, green, blue) while _grey has only 1 matrix (for greyscale).

! The program has been written in 2021. This is just an upload of it in my Github.

The functions in this program are:

GENERAL FUNCTIONS:
- swap_ints
	Used for swapping the values in the matrix for functions such as Rotate.

LOAD FUNCTIONS
- load_picture
	The main loading functions, checks what type of image is loaded to later on call
	a different function to save it
- load_b_w
	The function loads black and white pictures loaded from ascii files, so the ones with P1 as the magic word.
- load_grey
	Loads greyscale pictures written in ascii files so the ones with P2 as the magic word
- load_colors
	Loads rgb pictures from ascii files, magic word being P3
- free_picture_grey
	Frees up the space used by the greyscales pictures
- free_picture_color
	Frees up the space used by the rgb pictures
- load_colors_binary
	Loads rgb pictures from binary files, magic word being P6
- load_grey_binary
	Loads greyscale pictures from binary files, magic word being P5
- load_b_w_binary
	Load black and white pictures from binary files, magic word being P4

SELECT FUNCTIONS
- select_matrix
	The main Select function, check what type of select is (Select coordinates/Select All) or if the function is actually valid
- select_all_grey
	Selects everything from a greyscale/black and white picture
- select_all_color
	Selects everything from a rgb picture
- select_grey
	Selects a region from a greyscale/black and white picture
- select_color
	Selects a region from a rgp picture

CROP FUNCTIONS
- crop_grey
	Crops the selected area from a greyscale/black and white picture
- crop_color
	Crops the selected area from a rgb picture

ROTATE FUNCTIONS
- rotate
	The main rotate functions, calculates the angle and then calls rotate_90 or rotate_90_color depending on the type of picture
- rotate_90
	Rotates the selected area in the greyscale pictures for a 90 degree angle ((the rest of the angles are made by applying this function for x/90 times))
- rotate_90_color
	Rotates the selected area in the rgb picture
- rotate_all_grey
	Rotates the entire greyscale picture
- rotate_all_color
	Rotates the entire rgb picture

APPLY FUNCTIONS
- apply_main
	The main apply function, grabs the parameter introduced by the user (if there's one) and calls the specific function for it
- apply_edge
	The function for applying the edge effect by using the 3x3 kernel matrix
- get_apply_coords
	Gets the coords used for apply, checking wether or not the selected area is actually the entire picture or not so it can skip the borders( since they don't get affected)
- apply_effect
	The base function for applying different effects, all of them use this
- apply_sharpen
	The function for applying the sharpen effect
- matrix_allocation
	Allocates the temportal matrixes for saving the values resulted by applying the
	kernel matrix on the picture pixels
- apply_blur
	The function for applying the blur effect
- apply_gaussy
	The function for applying the gaussian_blur effect

SAVE FUNCTIONS
- save_matrix
	The main function of save, checks wether or not it needs to be saved in an ascii
	file or binary one
- print_matrix_color
	Prints the rgb matrix into the ascii file
- print_matrix_binary_grey
	Prints the greyscale matrix into the binary file
- print_matrix_binary_color
	Prints the rgb matrix into the binary file
- print_magicword
	Prints the magic word into the file
- print_matrix_grey
	Prints the greyscale matrix into the ascii file

exit_program
	Exit the program "gracefully" and deallocates the memory used