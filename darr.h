#ifndef DARR_H_
#define DARR_H_

#include <stdlib.h>
#include <assert.h>

#ifndef DARR_DEFAULT_RESERVE
#define DARR_DEFAULT_RESERVE 64
#endif /* DARR_DEFAULT_RESERVE */

#ifndef darr_dynarr_reserve
#define darr_dynarr_reserve(dynarr, new_reserve)                        \
  do {                                                                  \
    void *dar__new_array;                                               \
    if ((new_reserve) > (dynarr)->reserved) {                           \
      if ((dynarr)->reserved == 0) {                                    \
        (dynarr)->reserved = DARR_DEFAULT_RESERVE;                      \
      }                                                                 \
      while ((new_reserve) > (dynarr)->reserved) {                      \
        (dynarr)->reserved *= 2;                                        \
      }                                                                 \
      dar__new_array = realloc((dynarr)->array, (dynarr)->reserved * sizeof *(dynarr)->array); \
      if (dar__new_array) (dynarr)->array = dar__new_array;             \
      assert((dynarr)->array != NULL && "allocation failed");           \
    }                                                                   \
  } while (0)
#endif /* darr_dynarr_reserve */

#ifndef darr_dynarr_insert
#define darr_dynarr_insert(dynarr, new_item)            \
  do {                                                  \
    darr_dynarr_reserve((dynarr), (dynarr)->count + 1); \
    (dynarr)->array[(dynarr)->count++] = (new_item);    \
  } while (0)
#endif /* da_append */

#define darr_dynarr_insert_many(array, new_items, new_items_count)      \
  do {                                                                  \
    array_reserve((array), (array)->count + (new_items_count));         \
    memcpy((array)->array + (array)->count, (new_items), (new_items_count) * sizeof *(array)->array); \
    (array)->count += (new_items_count);                                \
  } while (0)

#define darr_dynarr_make_inside(type)           \
  type *array;                                  \
  u64 count;                                    \
  u64 reserved

#define darr_dynarr_make_iter_inside(type)      \
  type *array;                                  \
  u64 count;                                    \
  u64 reserved;                                 \
  type *iter

#define darr_dynarr_make(type, name)            \
  typedef struct {                              \
    darr_dynarr_make_inside(type);              \
  } name

#define darr_dynarr_make_iter(type, name)       \
  typedef struct {                              \
    darr_dynarr_make_iter_inside(type);         \
  } name

#define darr_iter_to_index(dynarr_iter, index)                          \
  (((dynarr_iter)->count > index ? ((dynarr_iter)->iter = (dynarr_iter)->array + index) : 0))

#define darr_iter_first(dynarr_iter) darr_iter_to_index((dynarr_iter), 0)
#define darr_iter_next(dynarr_iter) darr_iter_to_index((dynarr_iter), (u64) ((dynarr_iter)->iter - (dynarr_iter)->array + 1))
#define darr_iter_forward(dynarr_iter, count) darr_iter_to_index((dynarr_iter), (u64) ((dynarr_iter)->iter - (dynarr_iter)->array + (count)))
#define darr_iter_prev(dynarr_iter) darr_iter_to_index((dynarr_iter), (u64) ((dynarr_iter)->iter - (dynarr_iter)->array - 1))

#define darr_iter_peek_index(dynarr_iter, index) \
  ((dynarr_iter)->count > index ? (dynarr_iter)->array + index : (void *)0)

#define darr_iter_peek_next(dynarr_iter) darr_iter_peek_index((dynarr_iter), (u64) ((dynarr_iter)->iter - (dynarr_iter)->array + 1))
#define darr_iter_peek_forward(dynarr_iter, count) darr_iter_peek_index((dynarr_iter), (u64) ((dynarr_iter)->iter - (dynarr_iter)->array + (count)))
#define darr_iter_peek_prev(dynarr_iter) darr_iter_peek_index((dynarr_iter), (u64) ((dynarr_iter)->iter - (dynarr_iter)->array - 1))

#ifndef DARR_KEEP_PREFIX
#define dynarr_insert darr_dynarr_insert
#define dynarr_reserve darr_dynarr_reserve
#define dynarr_insert_many darr_dynarr_insert_many

#define dynarr_make_inside darr_dynarr_make_inside
#define dynarr_make_iter_inside darr_dynarr_make_iter_inside
#define dynarr_make darr_dynarr_make
#define dynarr_make_iter darr_dynarr_make_iter

#define iter_to_index darr_iter_to_index
#define iter_first darr_iter_first
#define iter_next darr_iter_next
#define iter_prev darr_iter_prev

#define iter_peek_index darr_iter_peek_index
#define iter_peek_next darr_iter_peek_next
#define iter_peek_forward darr_iter_peek_forward
#define iter_peek_prev darr_iter_peek_prev
#endif /* DARR_KEEP_PREFIX */

#endif /* DARR_H_ */
