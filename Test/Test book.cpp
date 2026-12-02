#include <iostream>
#include <fstream>
#include "../Module/data.hpp"
#include "../Module/Router.hpp"
#include "../Module/SeatManager.hpp"

int main() {
    std::fstream trip_file("../DataBase/Trip.txt", std::ios::in);
    std::fstream seat_file("../DataBase/Seat.txt", std::ios::in | std::ios::binary);
    std::fstream ticket_file("../DataBase/Ticket.txt", std::ios::binary);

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

    // from 1 to 0 BFS 
    std::cout << "Enter command: from 1 to 0 DFS 3\nEnter: ";
    std::string cmd; std::cin >> cmd;

    router::cli_from_to(cmd, Bucket, graph, start);


    // pick
    std::cout << "\nEnter command: pick 0 \nEnter: ";
    std::cin >> cmd;
    SeatManager::cli_pick(cmd, Bucket, start, trip_file, Bucket_seat, Bucket_rc, Bucket_ticket, Bucket_customer);



    trip_file.close();
    seat_file.close();
    ticket_file.close();

}