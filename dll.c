#include "dll.h"
#include <assert.h>
#include <stdlib.h>

m_node_t *
m_back(const m_dll_t *const list){
  assert(list != NULL);
  m_node_t *back = list->head;
  while(back && back->next){
    back = back->next;
  }
  return back;
}


m_node_t *
m_front(const m_dll_t *const list){
  return list->head;
}

void *
m_at(const m_dll_t *const list, size_t index){
  assert(list->size > index);
  size_t i = 0;
  m_node_t *p = list->head;
  while(i < index){
    p = p->next;
    i++;
  }
  return p->data;
}

m_node_t *
m_new_node(void *data){
  m_node_t *new = (m_node_t *)malloc(sizeof(m_node_t));
  new->next = NULL;
  new->prev = NULL;
  new->data = data;
  return new;
}

int
m_append(m_dll_t *restrict list, void *restrict data){
  m_node_t *current = list->head;
  m_node_t *new = m_new_node(data);
  if(current == NULL){
    list->head =  new;
    return ++list->size;
  }
  while(current->next){
    current = current->next;
  }
  new->prev = current;
  current->next = new;
  return ++list->size;
}
int
m_insert(m_dll_t *restrict list, void *restrict data, size_t index){
  assert(index <= list->size);
  if(index == list->size) return m_append(list, data);
  m_node_t *new = m_new_node(data);
  m_node_t *current = list->head;
  size_t i = 0;
  while(i < index){
    current = current->next;
    i++;
  }
  if(current == list->head){
    list->head = new;
    new->next = current;
    current->prev = new;
  }else{
    m_node_t *prev = current->prev;
    new->prev = prev;
    new->next = current;
    prev->next = new;
    current->prev = new;
  }
  return ++list->size;
}
void *
m_remove(m_dll_t *list){
  if(!list) return NULL;
  m_node_t *back = m_back(list);
  if(!back) return NULL;
  void *d = back->data;
  if(back == list->head)
    list->head = NULL;
  else{
    back->prev->next = NULL;
  }
  free(back);
  return d;
}
void *
m_remove_at(m_dll_t *list, size_t index){
  if(!list) return NULL;
  assert(index < list->size);
  if(list->size && index == list->size -1) return m_remove(list);
  m_node_t *current = list->head;
  size_t i = 0;
  while(i < index){
    current = current->next;
    i++;
  }
  list->size--;
  if(current == list->head){
    list->head = current->next;
    list->head->prev = NULL;
  }else{
    current->prev->next = current->next;
    current->next->prev = current->prev;
  }
  void *d = current->data;
  free(current);
  return d;
}

void
m_free_list(m_dll_t *list){
  m_node_t *cur = list->head;
  while(cur){
    m_node_t *next = cur->next;
    free(cur);
    cur = next;
  }
}
m_dll_t *
m_listify(m_dll_t *dest, void *data, size_t size, size_t n){
  m_dll_t *list = dest ? dest : calloc(1, sizeof(m_dll_t));
  size_t i = 0;
  while(i < n){
    m_append(list, (char *)data+(i*size));
    i++;
  }
  return list;
}
