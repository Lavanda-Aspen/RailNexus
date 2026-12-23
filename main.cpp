#include "Module/data.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include "Lib/Vector.hpp"
#include "Lib/DFS.hpp"
#include "Lib/Sort.hpp"
#include "Module/Router.hpp"
#include "Module/SeatManager.hpp"
#include "Module/TicketManager.hpp"

void cli_help(const std::string cmd) {
    if (cmd != "help") return;

    std::cout << 
        "=== RailNexus CLI Manual ===\n"
        "help\n"
        "from <station_A> to <station_B> <type>\n"
        "    type = price, time, BFS, DFS <max>\n\n"
        "Commands:\n"
        "  - help                          : Show system instructions.\n"
        "  - from <A> to <B> <type>        : Search routes (DFS/ BFS/ price, time).\n"
        "  - pick                          : Select a trip from search results & view seats.\n"
        "  - book <row> <col> <money>      : Book seat on the picked trip.\n"
        "  - undo                          : go back to the last trip.\n"
        "  - find <ticket>                 : Look up ticket via Hash Table.\n"
        "  - cancel <ticket>               : Cancel ticket, push to Stack & notify queue.\n"
        "  - exit                          : end terminal.\n";
}






int main() {
    std::fstream trip_file("DataBase/Trip.txt", std::ios::in | std::ios::binary);
    std::fstream seat_file("DataBase/Seat.txt", std::ios::in | std::ios::binary);
    std::fstream ticket_file("DataBase/Ticket.txt", std::ios:: in | std::ios::binary);


    size_t start;
    Vector<Vector<edge>> graph;
    Vector<Vector<edge>> Bucket;
    Vector<Vector<size_t>> bucket_rc;
    Vector<Vector<char>> bucket_seat;
    HashMap<std::string, Ticket> Bucket_ticket(suitable_size);
    Stack<std::string> Stack_ticket;
    Vector<Vector<PriorityQueue<Customer>>> Bucket_customer;



    data::load_graph(trip_file, graph);
    data::load_seat(bucket_seat, bucket_rc, seat_file);
    data::load_ticket(ticket_file, Bucket_ticket);
    data::init_Bucket_customer(Bucket_customer, bucket_rc);

    std::cout << "loaded 0 - " << TOTAL_STATION - 1 << " Station | " << bucket_rc.size() << " trip\n";





    while (true) {
        std::string cmd; std::cout << "Enter: "; std::cin >> cmd;

        if (cmd == "book" || cmd == "undo") {
            std::cout << "you can only use this command while command 'pick' is running\n";
            continue;
        }


        if (cmd != "help" && cmd != "exit" && cmd != "from" && cmd != "find" && cmd != "cancel" && cmd != "pick" && cmd != "sort") {
            std::cout << "Invalid command :(\n";
            continue;
        }

        if (cmd == "exit") break;


        cli_help(cmd);
        Sort(cmd, Bucket, start);
        router::cli_from_to(cmd, Bucket, graph, start);
        SeatManager::cli_pick(cmd, Bucket, start, trip_file, bucket_seat, bucket_rc, Bucket_ticket, Bucket_customer, Stack_ticket);
        TicketManager::cli_find(cmd, Bucket_ticket, trip_file);
        TicketManager::cli_cancel(cmd, Bucket_ticket, bucket_rc, bucket_seat, Bucket_customer, Stack_ticket);     
    }
    


    trip_file.close();
    seat_file.close();
    ticket_file.close();
}






