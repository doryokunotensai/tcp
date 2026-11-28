#include <iostream>
#include <array>
#include <string> // Changed: stores each line typed by the user.
#include <asio.hpp> 

using asio::ip::tcp;

int main(int argc, char* argv[]) {
  try {
    if (argc != 2) {
      std::cerr << "Usage : client <host>" << '\n';
      return 1;
    }

    asio::io_context io_context;
    tcp::resolver resolver(io_context);

    tcp::resolver::results_type endpoints = resolver.resolve(argv[1], "6969");

    tcp::socket socket(io_context);
    asio::connect(socket, endpoints);

    for (;;)
      {
	std::string message;
	if (!std::getline(std::cin, message))
	  break;

	asio::write(socket, asio::buffer(message));

	std::array<char, 128> buf;
        std::error_code error;
	size_t len = socket.read_some(asio::buffer(buf), error);
	if (error == asio::error::eof) 
	  break;
	if (error)
	  throw std::system_error(error);

	std::cout.write(buf.data(), len);
	std::cout << '\n';

      }
  } catch (std::exception& e)
    {
      std::cerr << e.what() << '\n';
    }
}
