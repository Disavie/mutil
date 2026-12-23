#ifndef M_DLL_H
#define M_DLL_H
#include <stddef.h>

typedef struct m_node_t m_node_t;
typedef struct m_dll_t m_dll_t;

struct m_node_t{
  void *data;
  m_node_t *prev;
  m_node_t *next;
};

struct m_dll_t{
  m_node_t *head;
  size_t size;

};

/*
 * @list list to retrieve from
 * @return pointer to the first node in list or NULL if list is empty
 */
m_node_t * m_front(const m_dll_t *const list);
/*
 * @list list to retrieve from
 * @return pointer to the last node in list or NULL if list is empty
 */
m_node_t * m_back(const m_dll_t *const list);

/*
 * @list list to search
 * @index index to retrieve
 *
 * @return data at index
 */
void * m_at(const m_dll_t *const list, size_t index);
/*
 * @data data
 * @return new node containing data
 *  next = prev = NULL
 */
m_node_t * m_new_node(void *data);

/*
 * @list list to modify
 * @data data
 *
 * @return new size of list
 * 
 * appends a new node containing data to list
 */
int m_append(m_dll_t *restrict list, void *restrict data);
/*
 * @list list to modify
 * @data data
 * @index index to insert at
 *
 * @return new size of list
 * 
 * inserts a new node containing data to list
 */
int m_insert(m_dll_t *restrict list, void *restrict data, size_t index);


/*
 * @list list to remove from
 * @return data of removed node
 *
 * removes the last node from list
 */
void * m_remove(m_dll_t *list);

/*
 * @list list to remove from
 * @index index to remove
 *
 * @return data of removed node
 *
 * removes the node at index from list
 */

void * m_remove_at(m_dll_t *list, size_t index);
/*
 * @list list to free
 * 
 * frees all nodes inside list, if node(s) data was malloc'd they must be
 * freed before calling this function
 */
void m_free_list(m_dll_t *list);
/*
 * @dest destination, may be null
 * @data array
 * @size sizeof data elements
 * @n length of data
 *
 * @return pointer to list
 *
 * Create a new list of n elements from an array of n elements, each size bytes
 * big. Place into dest. if dest is null, a heap-allocated list is created
 */
m_dll_t * m_listify(m_dll_t *dest, void *data, size_t size, size_t n);
#endif
