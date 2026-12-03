CC=gcc
CFLAGS=-Wall -Wextra -std=c99

build: image_editor
image_editor: image_editor.c
	$(CC) $(CFLAGS) loading_the_will_to_edit.c image_editor.c -o image_editor
pack:
	zip -FSr 313CA_DianaIoanaDrugea_Tema3.zip README Makefile *.c *.h

clean:
	rm -f $(TARGETS)

.PHONY: pack clean

