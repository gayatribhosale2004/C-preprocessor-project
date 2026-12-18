exe: pre_comment.o pre_inclusion1.o pre_macro1.o pre_main.o
	gcc pre_comment.o pre_inclusion1.o pre_macro1.o pre_main.o -o mypreprocessor

pre_inclusion.o:pre_inclusion1.c header.h
	gcc -c pre_inclusion1.c
macro.o:pre_macro1.c header.h
	gcc -c pre_macro1.c
comment.o:pre_comment.c header.h
	gcc -c pre_comment.c
main.o:pre_main.c header.h
	gcc -c pre_main.c
clear:
	rm -r *.o
