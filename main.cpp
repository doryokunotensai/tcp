#include <asio.hpp>
#include <iostream>

void print(const std::error_code& /*e*/) {
  std::cout << "Hello, World (done!)\n";
}

int main() {
  asio::io_context io;
  asio::steady_timer t(io, asio::chrono::seconds(5));
  t.async_wait(&print);

  std::cout << "Hello, World (waiting!)\n";
  io.run();

  return 0;
}
