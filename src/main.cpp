#include <iostream>
#include <pqxx/pqxx>

int main() {
    std::cout << "sis ready (libpqxx " << PQXX_VERSION << ")\n";
    return 0;
}
