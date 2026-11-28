cmake_minimum_required(VERSION 3.15)
  project(tcp LANGUAGES CXX)

  set(CMAKE_CXX_STANDARD 20)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

  find_package(Threads REQUIRED)

  add_executable(client client.cpp)
  target_include_directories(client PRIVATE "/Users/dikpaal/dev/asio-1.38.2/include")
  target_link_libraries(client PRIVATE Threads::Threads)

  add_executable(server server.cpp)
  target_include_directories(server PRIVATE "/Users/dikpaal/dev/asio-1.38.2/include")
  target_link_libraries(server PRIVATE Threads::Threads)