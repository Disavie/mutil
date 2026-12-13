#ifndef MUTIL_H
#define MUTIL_H
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdint.h>

/*Reminder of using getopt
 * 
  const char *opts = "...";
  int opt;
  while((opt = getopt(argc, argv, opts)) != -1){
    switch(opt){
    ...

    }
  }
 *
 */
/*
 * string that contains char * and length (size_t)
 */
typedef struct{
  char *s;
  size_t l;
}mstring_t;

/*
 * @s string to be turned into mstring
 * @return allocated mstring_t, returns NULL an error and 
 *  errno is set
 *
 */
mstring_t * create_mstring(const char *s);
/*
 * @ms mstring
 * frees ms
 */
void free_mstring(mstring_t*ms);

/*
 * @s source string
 * @i1 index of start (inclusive)
 * @i2 index of end (noninclusive)
 *
 * @return allocated string or NULL if i2 <= i1
 */
char * slices(const char *s, size_t i1, size_t i2);
/*
 * @s source string
 * @ins string to be inserted
 * @i index of start (inclusive)
 *
 * @return allocated string
 */
char * inserts(const char *s, const char *ins, size_t i);
/*
 * @n number to get the bits of
 * @dest place where the bits get written out
 * @num number of bits to write
 *  ex: bits(0x99, buffer, 8) will only write out 8 bits instead of 16
 *
 * @return number of bits written
 */
int bits(int n, char *dest, size_t num);
/*
 * @n number to get the bits of
 * @num number of bits to write
 *  if this param is <1, it defaults to sizeof(n) * 8
 * @fmt like print functions
 * @... ^
 * writes the num bits of the number n, then follows with format
 * as specified by fmt
 *
 * @return number of bits written
 */
void print_bitsf(int n, int num, const char *fmt, ...);

/*
 * @s string
 * converts every char in s to uppercase
 * @return s
 */
char * supper(char *s);

/*
 * @s string
 * converts every char in s to lowercase
 * @return s
 */
char * slower(char *s);

void for_each(void *arr, size_t size, size_t n, void(*op)(void *, void *), void *arg);
#endif
