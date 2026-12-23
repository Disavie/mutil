CFLAGS = --std=c99 -Wall -Wextra -Wpedantic -fsanitize=address -g
LIBS = -lasan
LIB = libmutil.a
INSTALL_LIB = ${HOME}/.local/lib/
INSTALL_INC = ${HOME}/.local/include/mutil/

.PHONY : lib mutli.o dll.o clean install

test: test.c install
	cc ${CFLAGS} $< -lmutil -o $@

install : lib
	mkdir -p ${INSTALL_INC}
	cp  libmutil.a ${INSTALL_LIB}
	cp  mutil.h 	 ${INSTALL_INC}
	cp  dll.h 	 ${INSTALL_INC}

lib : mutil.o dll.o
	ar rcs ${LIB} $^

mutil.o: mutil.c mutil.h 
	cc ${CFLAGS} -c $< ${LIBS} -o $@

dll.o:	dll.c dll.h
	cc ${CFLAGS} -c $< ${LIBS} -o $@

clean :
	rm *.o *.a test
