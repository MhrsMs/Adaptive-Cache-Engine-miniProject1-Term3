#include "core/DoublyLinkedList.h"
DoublyLinkedList::DoublyLinkedList() {
  head.next = &tail;
  tail.prev = &head;
}
DoublyLinkedList::~DoublyLinkedList() { clear(); }
void DoublyLinkedList::linkBefore(CacheEntry *pos, CacheEntry *e) {
  e->prev = pos->prev;
  e->next = pos;
  pos->prev->next = e;
  pos->prev = e;
  ++count;
}
void DoublyLinkedList::unlink(CacheEntry *e) {
  e->prev->next = e->next;
  e->next->prev = e->prev;
  --count;
}
void DoublyLinkedList::pushFront(std::unique_ptr<CacheEntry> e) {
  linkBefore(head.next, e.release());
}
void DoublyLinkedList::pushBack(std::unique_ptr<CacheEntry> e) {
  linkBefore(&tail, e.release());
}
void DoublyLinkedList::moveToFront(CacheEntry *e) {
  unlink(e);
  linkBefore(head.next, e);
}
void DoublyLinkedList::remove(CacheEntry *e) {
  unlink(e);
  delete e;
}
void DoublyLinkedList::clear() {
  while (count)
    remove(front());
}
Entries DoublyLinkedList::entries(bool reverse) const {
  Entries out;
  auto p = reverse ? back() : front();
  for (size_t i = 0; i < count; ++i) {
    out.emplace_back(p->key, p->value);
    p = reverse ? p->prev : p->next;
  }
  return out;
}