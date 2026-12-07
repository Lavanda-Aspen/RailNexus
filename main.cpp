#include "Module/data.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include "Lib/Vector.hpp"
#include "Lib/DFS.hpp"
#include "Module/Router.hpp"
#include "Module/SeatManager.hpp"
#include "Module/TicketManager.hpp"

void cli_help(const std::string cmd) {
    if (cmd != "help") return;

    std::cout << 
        "=== RailNexus CLI Manual ===\n"
        "help\n"
        "from <station_A> to <station_B> <type>\n"
        "    type = trip, price, time, list <min> <max>\n\n"
        "Commands:\n"
        "  - help                          : Show system instructions.\n"
        "  - from <A> to <B> <type>        : Search routes (price/time/BFS/DFS).\n"
        "  - pick <index>                  : Select a trip from search results & view seats.\n"
        "  - book <row> <col> <money>      : Book seat on the picked trip.\n"
        "  - find <ticket>                 : Look up ticket.\n"
        "  - cancel <ticket>               : Cancel ticket.\n"
        "  - exit                          :exit program.\n";
}






int main() {
    std::fstream trip_file("DataBase/Trip.txt", std::ios::in);
    std::fstream seat_file("DataBase/Seat.txt", std::ios::in | std::ios::binary);
    std::fstream ticket_file("DataBase/Ticket.txt", std::ios::in | std::ios::binary);


    Vector<Vector<edge>> graph;
    Vector<Vector<edge>> Bucket;
    Vector<edge> current_route;
    Vector<Vector<size_t>> Bucket_rc;
    Vector<Vector<char>> Bucket_seat;
    Vector<Vector<PriorityQueue<Customer>>> Bucket_customer;
    HashMap<std::string, Ticket> Bucket_ticket;
    size_t start;

    data::load_graph(trip_file, graph);
    data::load_seat(Bucket_seat, Bucket_rc, seat_file);
    data::load_ticket(ticket_file, Bucket_ticket);
    data::init_Bucket_customer(Bucket_customer, Bucket_rc);

    
    std::cout << "If you are new to this program, try command <help> for more!\n";
    std::string cmd;

    while (true) {
        std::cout << "Enter: "; std::cin >> cmd;

        if (cmd == "exit") break;

        cli_help(cmd);
        router::cli_from_to(cmd, Bucket, graph, start);
        SeatManager::cli_pick(cmd, Bucket, start, trip_file, Bucket_seat, Bucket_rc, Bucket_ticket, Bucket_customer);
        TicketManager::cli_find(cmd, Bucket_ticket, trip_file);
        TicketManager::cli_cancel(cmd, Bucket_ticket, Bucket_rc, Bucket_seat, Bucket_customer);
    }


    trip_file.close();
    seat_file.close();
    ticket_file.close();
}






