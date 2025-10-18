#include "example.h"

#include <atomic>

std::atomic<int> guard{0};
int pay_load = 0;

int TestGuardLoad() {
  int p = -1;
  int g = guard.load(std::memory_order_acquire);
  if (g != 0) {
    p = pay_load;
  }
  return p;
}
void TestGuardStore() {
  pay_load = 42;
  guard.store(1, std::memory_order_release);
}

void TestAsm() {
  TestGuardLoad();
  TestGuardStore();
}
