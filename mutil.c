#include "./mutil.h"
#include <wchar.h>

mstring_t *
m_create_mstring(const char *s){
  mstring_t *ms = calloc(sizeof(mstring_t), 1);
  if(ms == NULL){
    return NULL;
  }
  ms->l = strlen(s);
  ms->s = calloc(strlen(s) + 1, sizeof(char));
  memcpy(ms->s, s, strlen(s) +1);
  return ms;
}

void
m_free_mstring(mstring_t*ms){
  free(ms->s);
  free(ms);
}

char *
m_slices(const char *s, size_t i1, size_t i2){
  if(i2 <= i1) return NULL;

  size_t dist = i2-i1;
  char *new = calloc(dist+1, sizeof(char));
  strncpy(new, s+i1, dist);
  //new[dist] = 0;
  return new;
}


char *
m_inserts(const char *s, const char *ins, size_t i){
  char *new = calloc(strlen(s) + strlen(ins) + 1, sizeof(char));
  strncpy(new, s, i);
  strncpy(new+i, ins, strlen(ins));
  strcpy(new+i+strlen(ins), s+i);
  return new;
}
size_t
m_bits2(unsigned n, char *dest, size_t num){
  for(size_t i = num; i-- > 0; ){
    dest[i] = (n & 1u) ? '1' : '0';
    n >>= 1;
  }
  return num;        /* always writes exactly num chars */
}
int 
m_bits(int n, char *dest, size_t num){

  int i = num - 1;
  while(i >= 0 && n != 0){
    dest[i] = (n & 1ULL) == 1 ? '1': '0';
    n >>= 1;
    i--;
  }
  return num - i;
}
void 
m_print_bitsf(int n, int num, const char *fmt, ...){
  if(num < 1)
    num = sizeof(n) * 8;

  char out[num + 1];
  out[num] = 0;
  int i = num - 1;
  while(i >= 0){
    out[i] = (n & 1ULL) == 1 ? '1': '0';
    n >>= 1;
    i--;
  }
  fprintf(stdout, "%-*.*s", num, num,out);

  va_list ap;
  va_start(ap, fmt);
  vfprintf(stdout, fmt, ap);
  va_end(ap);
}
void
m_for_each(void *arr, size_t size, size_t n, void(*op)(void *, void *), void *arg){
  for(size_t i = 0; i < n; i++){
    op((char *)arr+(size*i), arg);
  }
}

char *
m_supper(char *s){
  char *st = s;
  while(*s){
    if(isalpha(*s))
      *s = *s & ~(UINT32_C(1) << 5);
    s++;
  }
  return s = st;
}

char *
m_slower(char *s){
  char *st = s;
  while(*s){
    if(isalpha(*s))
      *s = *s | (UINT32_C(1) << 5);
    s++;
  }
  return s = st;
}
const char *
m_get_longest_str(const char **strs, size_t n){
  int longest_idx = -1;
  size_t longest_len = 0;
  int i = 0;
  while(i < n){
    if(strlen(strs[i]) > longest_len){
      longest_len = strlen(strs[i]);
      longest_idx = i;
    }
    i++;
  }

  return longest_idx == -1 ? NULL : strs[longest_idx];
}
int
m_get_longest_stri(const char **strs, size_t n){
  int longest_idx = -1;
  size_t longest_len = 0;
  int i = 0;
  while(i < n){
    if(strlen(strs[i]) > longest_len){
      longest_len = strlen(strs[i]);
      longest_idx = i;
    }
    i++;
  }

  return longest_idx;
}
const wchar_t *
m_get_longest_wstr(const wchar_t **strs, size_t n){
  int longest_idx = -1;
  size_t longest_len = 0;
  int i = 0;
  while(i < n){
    if(wcslen(strs[i]) > longest_len){
      longest_len = wcslen(strs[i]);
      longest_idx = i;
    }
    i++;
  }

  return longest_idx == -1 ? NULL : strs[longest_idx];
}
int
m_get_longest_wstri(const wchar_t **strs, size_t n){
  int longest_idx = -1;
  size_t longest_len = 0;
  int i = 0;
  while(i < n){
    if(wcslen(strs[i]) > longest_len){
      longest_len = wcslen(strs[i]);
      longest_idx = i;
    }
    i++;
  }

  return longest_idx;
}
void
m_to_human_readable(long size, char *dest, size_t n){
  assert(size >= 0);
  static const double kb = 1024.0;
  if(size <  kb)
    snprintf(dest, n, "%ldB", size); 
  else if( size >= kb && size < 1000 * kb)
    snprintf(dest, n, "%0.2lfKB", size/kb); 
  else if( size >= 1000 * kb && size < 1000000 * kb)
    snprintf(dest, n, "%0.2lfMB", size/(1000.0 * kb)); 
  else
    snprintf(dest, n, "%0.2lfGB", size/(1000000.0 * kb)); 
  //Dont have stuff more than a TB or idk bro
}
void
m_wto_human_readable(long size, wchar_t *dest, size_t n){
  assert(size >= 0);
  static const double kb = 1024.0;
  if(size <  kb)
    swprintf(dest, n, L"%ldB", size); 
  else if( size >= kb && size < 1000 * kb)
    swprintf(dest, n, L"%0.2lfKB", size/(kb)); 
  else if( size >= 1000 * kb && size < 1000000 * kb)
    swprintf(dest, n, L"%0.2lfMB", size/(1000 * kb)); 
  else
    swprintf(dest, n, L"%0.2lfGB", size/(1000000 * kb)); 
  //Dont have stuff more than a TB or idk bro

}

