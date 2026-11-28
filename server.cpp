#include <iostream>
#include <ctime>
#include <string>
#include <array>
#include <asio.hpp>

using asio::ip::tcp;

std::string make_daytime_string()
{
  using namespace std;
  time_t now = time(0);
  return ctime(&now);
}

int main()
{
  try
    {
      asio::io_context io_context;
      tcp::acceptor acceptor(io_context, tcp::endpoint(tcp::v4(), 6969));

      for (;;)
	{
	  tcp::socket socket(io_context);
	  acceptor.accept(socket);

	  while (true)
	    {
	      std::array<char, 128> buf;	  
	      std::error_code error;
	      size_t len = socket.read_some(asio::buffer(buf), error);

	      if (error == asio::error::eof)
		break;
	      if (error)
		throw std::system_error(error);


	      std::cout.write(buf.data(), len);
	      std::cout << '\n';
	      asio::write(socket, asio::buffer(buf.data(), len));
	    }
	}
    }
  catch (std::exception& e)
  {
    std::cerr << e.what() << std::endl;
  }
}
