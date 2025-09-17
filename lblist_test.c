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

#include <assert.h>

#define ELS_COUNT (32)

struct el {
  struct lblist l;
  unsigned int i;
};

static int same(const struct lblist *l, const unsigned int *want, size_t n) {
  const struct lblist *el = l->head;
  size_t i = 0;

  if (lblist_size(l) != n) {
    return 0;
  }
  if (lblist_is_empty(l) != (n == 0)) {
    return 0;
  }
  while (i < n) {
    if (el == l) {
      return 0;
    }
    if (((const struct el *)el)->i != want[i]) {
      return 0;
    }
    el = el->head;
    ++i;
  }
  return el == l;
}

static int isolated(const struct lblist *links) {
  return links->head == links && links->tail == links;
}

static void *collect(void *links, void *closure) {
  unsigned int **slot = closure;
  **slot = ((struct el *)links)->i;
  ++*slot;
  return 0;
}

static void *find_i(void *links, void *closure) {
  unsigned int want = *(unsigned int *)closure;
  struct el *el = links;
  return (el->i == want) ? el : 0;
}

static void *rm_current(void *links, void *closure) {
  (void)closure;
  lblist_rm(links);
  return 0;
}

static void test_empty(void) {
  struct lblist l;

  lblist_init(&l);
  assert(same(&l, 0, 0));
  assert(l.head == &l);
  assert(l.tail == &l);
}

static void test_ins_head_tail(void) {
  struct lblist l;
  struct el e1;
  struct el e2;
  struct el e3;

  e1.i = 1;
  e2.i = 2;
  e3.i = 3;

  lblist_init(&l);
  lblist_ins_head(&l, &e1.l);
  lblist_ins_head(&l, &e2.l);
  lblist_ins_head(&l, &e3.l);
  assert(same(&l, (unsigned int[]){3, 2, 1}, 3));

  lblist_init(&l);
  lblist_ins_tail(&l, &e1.l);
  lblist_ins_tail(&l, &e2.l);
  lblist_ins_tail(&l, &e3.l);
  assert(same(&l, (unsigned int[]){1, 2, 3}, 3));
}

static void test_ins_before_after(void) {
  struct lblist l;
  struct el e1;
  struct el e2;
  struct el e3;

  e1.i = 1;
  e2.i = 2;
  e3.i = 3;

  lblist_init(&l);
  lblist_ins_tail(&l, &e1.l);
  lblist_ins_tail(&l, &e3.l);
  lblist_ins_before(&e3.l, &e2.l);
  assert(same(&l, (unsigned int[]){1, 2, 3}, 3));

  lblist_init(&l);
  lblist_ins_tail(&l, &e1.l);
  lblist_ins_tail(&l, &e3.l);
  lblist_ins_after(&e3.l, &e2.l);
  assert(same(&l, (unsigned int[]){1, 3, 2}, 3));

  lblist_init(&l);
  lblist_ins_tail(&l, &e1.l);
  lblist_ins_tail(&l, &e3.l);
  lblist_ins_after(&e1.l, &e2.l);
  assert(same(&l, (unsigned int[]){1, 2, 3}, 3));
}

static void test_rm_head_tail(void) {
  struct lblist l;
  struct el e1;
  struct el e2;
  struct el e3;
  void *p;

  e1.i = 1;
  e2.i = 2;
  e3.i = 3;

  lblist_init(&l);
  p = lblist_rm_head(&l);
  assert(p == &l);
  assert(same(&l, 0, 0));

  p = lblist_rm_tail(&l);
  assert(p == &l);
  assert(same(&l, 0, 0));

  lblist_ins_tail(&l, &e1.l);
  lblist_ins_tail(&l, &e2.l);
  lblist_ins_tail(&l, &e3.l);

  p = lblist_rm_head(&l);
  assert(p == &e1.l);
  assert(isolated(&e1.l));
  assert(same(&l, (unsigned int[]){2, 3}, 2));

  p = lblist_rm_tail(&l);
  assert(p == &e3.l);
  assert(isolated(&e3.l));
  assert(same(&l, (unsigned int[]){2}, 1));
}

static void test_rm_isolates(void) {
  struct lblist l;
  struct el e1;
  struct el e2;
  struct el e3;

  e1.i = 1;
  e2.i = 2;
  e3.i = 3;

  lblist_init(&l);
  lblist_ins_tail(&l, &e1.l);
  lblist_ins_tail(&l, &e2.l);
  lblist_ins_tail(&l, &e3.l);

  lblist_rm(&e1.l);
  lblist_rm(&e2.l);
  assert(isolated(&e1.l));
  assert(isolated(&e2.l));
  assert(same(&l, (unsigned int[]){3}, 1));

  lblist_rm(&e1.l);
  assert(isolated(&e1.l));
  assert(same(&l, (unsigned int[]){3}, 1));

  lblist_ins_tail(&l, &e1.l);
  assert(same(&l, (unsigned int[]){3, 1}, 2));
}

static void test_cat(void) {
  struct lblist a;
  struct lblist b;
  struct el e1;
  struct el e2;
  struct el e3;
  struct el e4;

  e1.i = 1;
  e2.i = 2;
  e3.i = 3;
  e4.i = 4;

  lblist_init(&a);
  lblist_init(&b);
  lblist_ins_tail(&a, &e1.l);
  lblist_ins_tail(&a, &e2.l);
  lblist_ins_tail(&b, &e3.l);
  lblist_ins_tail(&b, &e4.l);
  lblist_cat(&a, &b);
  lblist_init(&b);
  assert(same(&a, (unsigned int[]){1, 2, 3, 4}, 4));
  assert(same(&b, 0, 0));

  lblist_init(&a);
  lblist_init(&b);
  lblist_ins_tail(&b, &e1.l);
  lblist_cat(&a, &b);
  assert(same(&a, (unsigned int[]){1}, 1));
}

static void test_for_each(void) {
  struct lblist l;
  struct el e1;
  struct el e2;
  struct el e3;
  unsigned int got[3];
  unsigned int *slot;
  unsigned int want;
  void *found;

  e1.i = 1;
  e2.i = 2;
  e3.i = 3;

  lblist_init(&l);
  lblist_ins_tail(&l, &e1.l);
  lblist_ins_tail(&l, &e2.l);
  lblist_ins_tail(&l, &e3.l);

  slot = got;
  assert(lblist_for_each(&l, collect, &slot) == 0);
  assert(slot == got + 3);
  assert(got[0] == 1 && got[1] == 2 && got[2] == 3);

  want = 2;
  found = lblist_for_each(&l, find_i, &want);
  assert(found == &e2.l);

  lblist_for_each(&l, rm_current, 0);
  assert(same(&l, 0, 0));
  assert(isolated(&e1.l));
  assert(isolated(&e2.l));
  assert(isolated(&e3.l));
}

static void test_many(void) {
  struct lblist l;
  struct el els[ELS_COUNT];
  unsigned int i;
  unsigned int want[ELS_COUNT];

  lblist_init(&l);
  i = 0;
  while (i < ELS_COUNT) {
    els[i].i = i;
    want[ELS_COUNT - 1 - i] = i;
    lblist_ins_head(&l, &els[i].l);
    ++i;
  }
  assert(same(&l, want, ELS_COUNT));

  i = 0;
  while (i < ELS_COUNT) {
    lblist_rm(&els[i].l);
    assert(isolated(&els[i].l));
    ++i;
  }
  assert(same(&l, 0, 0));
}

int main(void) {
  test_empty();
  test_ins_head_tail();
  test_ins_before_after();
  test_rm_head_tail();
  test_rm_isolates();
  test_cat();
  test_for_each();
  test_many();
  return 0;
}
