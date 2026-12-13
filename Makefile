LIB = libmutil.a


.PHONY : lib mutli.o clea

lib : mutil.o
	ar rcs ${LIB} $<

mutil.o : mutil.c
	gcc $< -o $@

clean :
	rm *.o *.a
