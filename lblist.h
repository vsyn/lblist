/* Copyright 2024 Julian Ingram
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * lblist is an intrusive circular doubly-linked list. Embed struct lblist in
 * a user struct and use it as a queue or a stack.
 */

#ifndef LBLIST_H
#define LBLIST_H

#include <stddef.h>

struct lblist {
  void *head;
  void *tail;
};

void lblist_init(struct lblist *l);
void lblist_ins_between(struct lblist *a, struct lblist *b,
                        struct lblist *links);
void lblist_rm(struct lblist *links);
size_t lblist_size(const struct lblist *l);
void *lblist_for_each(struct lblist *l,
                      void *(*action)(void *links, void *closure),
                      void *closure);
/* Concatenate b to the tail of l. Destroys b, which will require
 * re-initialisation, does not work with empty b. */
void lblist_cat(struct lblist *l, struct lblist *b);

static inline void lblist_ins_before(struct lblist *l, struct lblist *links) {
  lblist_ins_between(l->tail, l, links);
}

static inline void lblist_ins_after(struct lblist *l, struct lblist *links) {
  lblist_ins_between(l, l->head, links);
}

static inline void lblist_ins_head(struct lblist *l, struct lblist *links) {
  lblist_ins_after(l, links);
}

static inline void lblist_ins_tail(struct lblist *l, struct lblist *links) {
  lblist_ins_before(l, links);
}

/* returns the list if this list is empty. */
static inline void *lblist_rm_head(struct lblist *l) {
  struct lblist *head = l->head;
  lblist_rm(head);
  return head;
}

/* returns the list if this list is empty. */
static inline void *lblist_rm_tail(struct lblist *l) {
  struct lblist *tail = l->tail;
  lblist_rm(tail);
  return tail;
}

static inline int lblist_is_empty(const struct lblist *l) {
  return (l->head == l) ? 1 : 0;
}

#endif
