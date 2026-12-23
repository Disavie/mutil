#ifndef MUTIL_H
#define MUTIL_H
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdint.h>
#include <wchar.h>
#include <assert.h>
#include <dirent.h>
#include <sys/types.h>

#define check_eq(rc, val, msg)\
  if(rc == val){\
    const char *e = strerror(errno);\
    fprintf(stderr, "%s: %s\n", msg, e);\
    exit(EXIT_FAILURE);\
  }
#define check_neq(rc, val, msg)\
  if(rc != val){\
    const char *e = strerror(errno);\
    fprintf(stderr, "%s: %s\n", msg, e);\
    exit(EXIT_FAILURE);\
  }

#define m_is_set(flags, flag)\
   (flags & flag)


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
mstring_t * m_create_mstring(const char *s);
/*
 * @ms mstring
 * frees ms
 */
void m_free_mstring(mstring_t*ms);

/*
 * @s source string
 * @i1 index of start (inclusive)
 * @i2 index of end (noninclusive)
 *
 * @return allocated string or NULL if i2 <= i1
 */
char * m_slices(const char *s, size_t i1, size_t i2);
/*
 * @s source string
 * @ins string to be inserted
 * @i index of start (inclusive)
 *
 * @return allocated string
 */
char * m_inserts(const char *s, const char *ins, size_t i);
/*
 * @n number to get the bits of
 * @dest place where the bits get written out
 * @num number of bits to write
 *  ex: bits(0x99, buffer, 8) will only write out 8 bits instead of 16
 *
 * @return number of bits written
 */
int m_bits(int n, char *dest, size_t num);

/*
 * @n number to get the bits of
 * @dest place where the bits get written out
 * @num number of bits to write
 *  ex: bits(0x99, buffer, 8) will only write out 8 bits instead of 16
 *
 * @return number of bits written
 */
size_t m_bits2(unsigned n, char *dest, size_t num);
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
void m_print_bitsf(int n, int num, const char *fmt, ...);

/*
 * @s string
 * converts every char in s to uppercase
 * @return s
 */
char * m_supper(char *s);

/*
 * @s string
 * converts every char in s to lowercase
 * @return s
 */
char * m_slower(char *s);

void m_for_each(void *arr, size_t size, size_t n, void(*op)(void *, void *), void *arg);

/*
 * @type stringified type name
 *  ie "char" "int" etc..
 *  @return size in bits of type
 */
size_t m_get_size_bits(const char *type);

/*
 * @strs array of strings
 * @n length of strs
 * @return pointer to the longest string
 */
const char* m_get_longest_str(const char **strs, size_t n);
/*
 * @strs array of strings
 * @n length of strs
 * @return index of longest string in strs
 */
int m_get_longest_stri(const char **strs, size_t n);
/*
 * @strs array of wstrings
 * @n length of strs
 * @return pointer to the longest string
 */
const wchar_t * m_get_longest_wstr(const wchar_t **strs, size_t n);
/*
 * @strs array of wstrings
 * @n length of strs
 * @return index of longest string in strs
 */
int m_get_longest_wstri(const wchar_t **strs, size_t n);

/*
 * @size number to convert
 * @dest destination
 * @n lenth of dest
 *
 */
void m_to_human_readable(long size, char *dest, size_t n);
/*
 * @size number to convert
 * @dest destination
 * @n lenth of dest
 * Same as above but w i d e 
 */
void m_wto_human_readable(long size, wchar_t *dest, size_t n);

/*
 * @mode mode, obtained from stat.st_mode
 * @dest output 
 * @n length of dest, must be at least 10
 *
 * Writes to the first 10 bytes of dest in the form drwxrwxrwx (ls)
 */
void m_mode_to_permss(const mode_t mode, char *dest, size_t n);

/*
 * @haystack search
 * @needle bro
 * @return see below
 * strstr in reverse, returns a pointer to the begging of needle in haystack
 */
char * m_strrstr(const char *haystack, const char *needle);


/*
 * @path inode to check
 * @return nonegative is inode is a regular file otherwise 0
 */
int m_isregp(const char *const path);
#endif

/*
 * @d DIR * where entries get counted
 *  must not be NULL
 * @return a count of all entries in the d
 *  includes "..", "." and hidden
 *
 */
int m_count_all_entries(DIR *d);

/*
 * @d DIR * where entries get counted
 *  must not be NULL
 * @return a count of all visible entries in the d
 *  this DOESN'T count "..", and ".'  in addition to hidden
 */
int m_count_vis_entries(DIR *d);

/*
 * @str string that is getting matched
 * @candidate string that needs is characters to be present in str
 *
 * @return 1 if all charcters of candidate are present in str, otherwise 0
 *
 * Checks if all characters of candidate are present in str
 * TODO make this work with duplicate characters in candidate
 */
int m_unordered_fuzzy_match(const char * str, const char * candidate);

/*
 * @str string that is getting matched
 * @candidate string that needs is characters to be present in str
 *
 * @return 1 if all charcters of candidate are present, in order,
 *  in str, otherwise 0
 */
int m_ordered_fuzzy_match(const char * str, const char * candidate);

/*
 * @str string that will get edited in place
 * @kill charcter to be replaced
 * @replace the charcter that will replace kill
 *
 * @return a pointer to str
 */
char * m_sreplacech(char *str, char kill, char replace);

/*
 * @str string that will get edited in place
 * @kill charcter to be replaced
 * @replace the charcter that will replace kill
 *
 * @return a pointer to str
 *
 * Replaces ALL instances of kill with replace
 */
char * m_sreplacechr(char *str, char kill, char replace);
