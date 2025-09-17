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
 */

#include "lblist.h"

void lblist_init(struct lblist *l) {
  l->head = l;
  l->tail = l;
}

void lblist_ins_between(struct lblist *a, struct lblist *b,
                        struct lblist *links) {
  a->head = links;
  b->tail = links;
  links->head = b;
  links->tail = a;
}

void lblist_rm(struct lblist *links) {
  struct lblist *head = links->head;
  struct lblist *tail = links->tail;
  tail->head = head;
  head->tail = tail;
  links->head = links;
  links->tail = links;
}

size_t lblist_size(const struct lblist *l) {
  const struct lblist *el = l->head;
  size_t count = 0;
  while (el != l) {
    ++count;
    el = el->head;
  }
  return count;
}

void *lblist_for_each(struct lblist *l,
                      void *(*action)(void *links, void *closure),
                      void *closure) {
  struct lblist *el = l->head;
  while (el != l) {
    /* save next to allow for removal of the current item inside the callback */
    struct lblist *next = el->head;
    void *p = action(el, closure);
    if (p != 0) {
      return p;
    }
    el = next;
  }
  return 0;
}

void lblist_cat(struct lblist *l, struct lblist *b) {
  struct lblist *b_head = b->head;
  struct lblist *b_tail = b->tail;
  struct lblist *l_tail = l->tail;

  l_tail->head = b_head;
  b_head->tail = l_tail;
  l->tail = b_tail;
  b_tail->head = l;
}
