#include <iostream>
#include <string>
#include "../Module/TicketManager.hpp"

int main() {
    HashMap<std::string, Ticket> Bucket_ticket(1009);

    Vector<Vector<size_t>> Bucket_rc;
    Vector<Vector<char>> Bucket_seat;
    Vector<Vector<PriorityQueue<Customer>>> Bucket_customer;

    Vector<size_t> rc;
    rc.push_back(4);
    rc.push_back(4);
    Bucket_rc.push_back(rc);

    Vector<char> seats;
    Vector<PriorityQueue<Customer>> customers;

    for (size_t i = 0; i < 16; i++) {
        seats.push_back('0');
        customers.push_back(
            PriorityQueue<Customer>(MAX_WAITING_CUSTOMER)
        );
    }

    Bucket_seat.push_back(seats);
    Bucket_customer.push_back(customers);

    // Create booked seats
    TicketManager::place_ticket(
        Bucket_ticket, 1, 1, 2, "CustomerA",
        Bucket_rc, Bucket_seat
    );

    TicketManager::place_ticket(
        Bucket_ticket, 1, 1, 3, "CustomerB",
        Bucket_rc, Bucket_seat
    );

    // Add waiting customers
    Bucket_customer[0][7].enqueue(
        {"CustomerC", 500, 1, 1, 3}
    );

    Bucket_customer[0][7].enqueue(
        {"CustomerD", 800, 1, 1, 3}
    );

    std::cout << "Enter command: cancel <ticket_id>\n";
    std::cout << "Enter: ";

    std::string cmd;
    std::cin >> cmd;

    TicketManager::cli_cancel(
        cmd, Bucket_ticket, Bucket_rc,
        Bucket_seat, Bucket_customer
    );

    std::cout << "\nRemaining tickets: "
              << Bucket_ticket.size() << '\n';

    std::cout << "Seat (1,2): "
              << Bucket_seat[0][6] << '\n';

    std::cout << "Seat (1,3): "
              << Bucket_seat[0][7] << '\n';

    std::cout << "Waiting customers: "
              << Bucket_customer[0][7].sizeQ() << '\n';

    Ticket result;

    if (Bucket_ticket.get("VE000001103", result)) {
        std::cout << "Seat (1,3) owner: "
                  << result.name << '\n';
    }

    return 0;
}