CFLAGS = --std=c99 -Wall
LIB = libmutil.a
INSTALL_LIB = ${HOME}/.local/lib/
INSTALL_INC = ${HOME}/.local/include/

.PHONY : lib mutli.o clea install

install : lib
	cp  libmutil.a ${INSTALL_LIB}
	cp  mutil.h 	 ${INSTALL_INC}

lib : mutil.o
	ar rcs ${LIB} $<

mutil.o : mutil.c mutil.h
	cc ${CFLAGS} -c $< -o $@

clean :
	rm *.o *.a
