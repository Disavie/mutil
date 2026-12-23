#include <mutil/mutil.h>
#include <mutil/dll.h>

#include "dll.h"
#include "errno.h"

void test_empty(void){
  m_dll_t list = {0};
  assert(list.size == 0);
  m_node_t * n = m_back(&list);
  assert(n == NULL);
  n = m_front(&list);
  assert(n == NULL);
  n = m_remove(&list);
  assert(n == NULL);
  m_free_list(&list);
}

void test_one(void){
  m_dll_t list = {0};
  int a = 1;// b = 2, c = 3;
  size_t s = m_append(&list, &a); 
  assert(list.head != NULL);
  assert(list.size == 1);
  assert(list.size == s);
  m_node_t *n = m_back(&list);
  check_neq(n, list.head, "m_back");
  n = m_front(&list);
  check_neq(n, list.head, "m_front");
  int x = *(int *)m_at(&list, 0);
  assert(x == 1);

  n = m_remove(&list);
  assert(*(int *)n == 1);
  n = m_remove(&list);
  assert(n == NULL);

  m_free_list(&list);
}

void test_two(void){
  m_dll_t list = {0};
  int a = 1, b = 2;// c = 3;
  m_append(&list, &a); 
  assert(list.size == 1);
  m_append(&list, &b); 
  assert(list.size == 2);
  m_node_t *n = m_front(&list);
  check_neq(n, list.head, "m_front");
  n = m_remove(&list);
  assert(*(int *)n == 2);
  n = m_remove(&list);
  assert(*(int *)n == 1);
  n = m_remove(&list);
  assert(n == NULL);
  m_free_list(&list);
}

void test_lisify(void){
  int arr[] = {1,2,3,4,5};
  m_dll_t *list = m_listify(NULL, arr, sizeof(*arr), 5);
  assert(list->size == 5);
  m_free_list(list);
  free(list);
}

void test_insert_front(void){
  m_dll_t list = {0};
  int a = 1;// b = 2, c = 3;
  size_t size = m_insert(&list, &a, 0);
  assert(size == 1);
  assert(list.head->prev == NULL);
  assert(list.head->next == NULL);
  assert(*(int *)list.head->data == 1);

  m_free_list(&list);
}
void test_insert_between(void){
  m_dll_t list = {0};
  int a = 1, b = 2, c = 3;
  size_t size = m_append(&list, &a);
  size = m_append(&list, &c);
  assert(size == 2);
  size = m_insert(&list, &b, 1);
  assert(size == 3);
  assert(*(int *)list.head->next->data == 2);

  m_free_list(&list);
}

void test_remove_at_front(void){
  m_dll_t list = {0};
  int a = 1, b = 2;// c = 3;
  m_append(&list, &a); 
  assert(list.size == 1);
  m_append(&list, &b); 
  assert(list.size == 2);
  m_node_t *n = m_front(&list);
  check_neq(n, list.head, "m_front");

  void *d = m_remove_at(&list, 0);
  assert(list.size == 1);
  assert(*(int *)d == 1);
  assert(d == &a);
  assert(list.head->data == &b);
  assert(list.head->next == NULL);
  assert(list.head->prev == NULL);
  m_free_list(&list);
}


int
main(){
  test_empty();
  test_one();
  test_two();
  test_lisify();
  test_insert_front();
  test_insert_between();
  test_remove_at_front();

  return 0;
}
