#pragma once

#include <iostream>
#include <string>
#include "../Lib/SAC.hpp"
#include "../Lib/HashMap.hpp"
#include "../Lib/Vector.hpp"
#include "../Lib/PriorityQueue.hpp"
#include "SeatManager.hpp"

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
             Bucket_seat[trip_id - 1][row * Bucket_rc[trip_id - 1][0] + col] = '1';
             std::cout << "Your ticket: " << ticket_data.ticket_id << "\n";
    }
}