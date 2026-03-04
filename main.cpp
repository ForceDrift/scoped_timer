#include "timer.h"
#include <chrono>
#include <thread>
int main(int argc, char *argv[]) {
  ScopedTimer<std::chrono::seconds> t("nice", [](auto name, auto dist) {
    std::clog << "LOG: " << name << " took exactly " << dist << "ms"
              << std::endl;
  });
  std::this_thread::sleep_for(std::chrono::seconds(1));
  return 0;
}
