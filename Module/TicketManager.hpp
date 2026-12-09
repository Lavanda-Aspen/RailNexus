#pragma once

#include <iostream>
#include <string>
#include "../Lib/SAC.hpp"
#include "../Lib/HashMap.hpp"
#include "../Lib/Vector.hpp"
#include "../Lib/PriorityQueue.hpp"
#include <fstream>
#include <cstring>
namespace TicketManager {
    Ticket init_ticket_data(size_t trip_id, size_t row, size_t col, std::string user_name) {
        Ticket ticket_data;
        snprintf(ticket_data.ticket_id, sizeof(ticket_data.ticket_id), "VE%06zu%zu%02zu", trip_id, row, col);

        std::memset(ticket_data.name, 0, MAX_NAME_LENGTH);
        std::memcpy(ticket_data.name, user_name.data(), user_name.length());
        
        return ticket_data;
    }

    void place_ticket(HashMap<std::string, Ticket>& Bucket_ticket, size_t trip_id, size_t row, size_t col, std::string user_name, Vector<Vector<size_t>>& Bucket_rc, Vector<Vector<char>>& Bucket_seat) {
             Ticket ticket_data = init_ticket_data(trip_id, row, col, user_name);
             Bucket_ticket.put(std::string(ticket_data.ticket_id), ticket_data);
             Bucket_seat[trip_id][row * Bucket_rc[trip_id][1] + col] = '1';
             std::cout << "Your ticket: " << ticket_data.ticket_id << "\n";
    }
    void cli_find(const std::string cmd,
                HashMap<std::string, Ticket>& Bucket_ticket,
                std::fstream& trip_file) {
        if (cmd != "find") return;

        auto s = std::chrono::steady_clock::now();

        std::string id;
        std::cin >> id;

        if (id.length() != 11 ||
        id.substr(0, 2) != "VE" ||
        id.find_first_not_of("0123456789", 2) != std::string::npos) {
            std::cout << "Invalid ticket ID\n";
            return;
        }


        Ticket ticket_data;

        if (!Bucket_ticket.get(id, ticket_data)) {
            std::cout << "Ticket not found\n";
            return;
        }

        std::cout << "Ticket ID: " << ticket_data.ticket_id << '\n';
        std::cout << "Name: " << ticket_data.name << '\n';

        std::string trip_id = id.substr(2, 6);

        std::cout << "Trip ID: " << trip_id << '\n';
        std::cout << "Row: " << id.substr(8, 1) << '\n';
        std::cout << "Column: " << id.substr(9, 2) << '\n';

        Trip trip_data;
        trip_file.clear();
        trip_file.seekg(0, std::ios::beg);

        while (trip_file.read(
            reinterpret_cast<char*>(&trip_data), sizeof(Trip))) {

            if (trip_id == trip_data.trip_id) {
                std::cout << "From: " << trip_data.from << '\n';
                std::cout << "To: " << trip_data.to << '\n';
                std::cout << "Price: " << trip_data.price << " K VND\n";
                std::cout << "Time: " << trip_data.minute << " minutes\n";
                break;
            }
        }

        auto e = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(e - s);
        std::cout << "find_ticket: " << ms.count() << " ms\n"; 
    }

    void cli_cancel(
        const std::string cmd,
        HashMap<std::string, Ticket>& Bucket_ticket,
        Vector<Vector<size_t>>& Bucket_rc,
        Vector<Vector<char>>& Bucket_seat,
        Vector<Vector<PriorityQueue<Customer>>>& Bucket_customer
    ) {
        if (cmd != "cancel") return;

        auto s = std::chrono::steady_clock::now();

        std::string id;
        std::cin >> id;

        // Check ticket ID
        if (id.length() != 11 ||
            id.substr(0, 2) != "VE" ||
            id.find_first_not_of("0123456789", 2) != std::string::npos) {
            std::cout << "Invalid ticket ID\n";
            return;
        }

        Ticket ticket_data;

        if (!Bucket_ticket.get(id, ticket_data)) {
            std::cout << "Ticket not found\n";
            return;
        }

        // Get trip ID, row and column
        size_t trip_id = std::stoull(id.substr(2, 6));
        size_t row = std::stoull(id.substr(8, 1));
        size_t col = std::stoull(id.substr(9, 2));

        if (trip_id == 0 || trip_id > Bucket_rc.size() ||
            trip_id > Bucket_seat.size() ||
            trip_id > Bucket_customer.size()) {
            std::cout << "Invalid trip ID\n";
            return;
        }

        if (row >= Bucket_rc[trip_id][0] ||
            col >= Bucket_rc[trip_id][1]) {
            std::cout << "Invalid seat position\n";
            return;
        }

        size_t pos = row * Bucket_rc[trip_id][1] + col;

        if (pos >= Bucket_seat[trip_id].size() ||
            pos >= Bucket_customer[trip_id].size()) {
            std::cout << "Invalid seat position\n";
            return;
        }

        // Remove ticket and release seat
        Bucket_ticket.remove(id);
        Bucket_seat[trip_id][pos] = '0';

        std::cout << "Ticket cancelled successfully\n";

        // Check waiting customers
        Customer customer;

        if (Bucket_customer[trip_id][pos].dequeue(customer)) {
            std::cout << "Next customer: "
                    << customer.user_name << '\n';

            place_ticket(
                Bucket_ticket,
                customer.trip_id,
                customer.row,
                customer.col,
                customer.user_name,
                Bucket_rc,
                Bucket_seat
            );
        }

        auto e = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(e - s);
        std::cout << "cancel_ticket: " << ms.count() << " ms\n"; 
    }
}