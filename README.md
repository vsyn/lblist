# lblist

Doubly-linked list library. Insertions and removals are branchless.

Each list has a sentinel `struct lblist` where, if the list is empty, `head` and `tail` point back to itself. For the sentinel, `head` is the first node and `tail` is the last. For an element they are next and prev.

This library does no memory handling, `struct lblist` should be the first element of any structure intended to be listed.

## Insert / remove

- `lblist_ins_before(node, links)` / `lblist_ins_after(node, links)` insert relative to any node, including the sentinel.
- `lblist_ins_head` / `lblist_ins_tail` are after / before the sentinel.
- `lblist_ins_between(a, b, links)` splices `links` into an existing `a - b` edge. `a` and `b` must already be adjacent.
- `lblist_rm` unlinks a node and isolates it (`head` / `tail` point at itself), so a second remove is a no-op.
- `lblist_rm_head` / `lblist_rm_tail` return the sentinel if the list is empty. Check `lblist_is_empty` first.

## Concatenate

`lblist_cat(l, b)` appends `b` to `l`. `b` must be non-empty. `b` is left unusable and must be passed to `lblist_init` again before reuse.

## Iteration

`lblist_for_each` walks from head to tail. The callback may remove the current node. Removing the next node, or inserting after the current node is not supported.
