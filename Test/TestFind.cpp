#include <iostream>
#include <fstream>
#include <string>
#include "../Module/data.hpp"
#include "../Module/TicketManager.hpp"

int main() {
    std::fstream ticket_file("../DataBase/Ticket.txt", std::ios::in);
std::fstream trip_file("../DataBase/Trip.txt", std::ios::in);

    if (!ticket_file.is_open() || !trip_file.is_open()) {
        std::cout << "Cannot open data files\n";
        return 1;
    }

    HashMap<std::string, Ticket> Bucket_ticket(1009);
    data::load_ticket(ticket_file, Bucket_ticket);
    std::cout << "Loaded tickets: "
          << Bucket_ticket.size() << '\n';

    std::string cmd;

    std::cout << "Enter command: find <ticket_id>\n";
    std::cout << "Enter: ";
    std::cin >> cmd;

    TicketManager::cli_find(cmd, Bucket_ticket, trip_file);

    ticket_file.close();
    trip_file.close();

    return 0;
}