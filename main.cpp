#define BOOST_ASIO_HAS_IO_URING 1
#define BUFFER_SIZE 10

#include <boost/asio.hpp>
#include <boost/asio/stream_file.hpp>
#include <iostream>
#include <vector>

int main()
{
    boost::asio::io_context io_context;

    boost::asio::stream_file file1(
        io_context, "1.txt", boost::asio::stream_file::read_only);

    boost::asio::stream_file file2(
        io_context, "2.txt", boost::asio::stream_file::read_only);

    std::vector<char> arr1(BUFFER_SIZE);
    std::vector<char> arr2(BUFFER_SIZE);
    std::vector<char> results;

    auto handler = [&](const boost::system::error_code& ec,
                       std::size_t n,
                       std::vector<char>& arr)
    {
        if (!ec)
        {
            results.insert(results.end(), arr.begin(), arr.begin() + n);
        }
    };

    file1.async_read_some(
        boost::asio::buffer(arr1),
        [&](const boost::system::error_code& ec, std::size_t n)
        {
            handler(ec, n, arr1);
        });

    file2.async_read_some(
        boost::asio::buffer(arr2),
        [&](const boost::system::error_code& ec, std::size_t n)
        {
            handler(ec, n, arr2);
        });

    io_context.run();

    for (char c : results)
    {
        std::cout << c;
    }

    return 0;
}
