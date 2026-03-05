#include "timer.h"
#include <chrono>
#include <iostream>
#include <thread>

void testNormal() {

  std::cout << "\n--- Test Function ---" << std::endl;
  ScopedTimer<std::chrono::seconds> t("NormalTimer", [](auto name, auto dist) {
    std::clog << "LOG: " << name << " took exactly " << dist << "ms"
              << std::endl;
  });
  std::this_thread::sleep_for(std::chrono::seconds(1));
}

void testMoveSemantics() {
  std::cout << "\n--- Test Move Semantics ---" << std::endl;
  ScopedTimer<> *timerPtr;
  {
    auto t = ScopedTimer<>("MovedTimer", [](std::string_view name,
                                            long long duration) {
      std::cout << name << " finished, took " << duration << "ms" << std::endl;
    });
    timerPtr = new ScopedTimer<>(std::move(t));
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  std::cout << "Moving done." << std::endl;
  delete timerPtr;
}

int main(int argc, char *argv[]) {
  testNormal();
  std::cout << '\n';

  testMoveSemantics();
  return 0;
}
