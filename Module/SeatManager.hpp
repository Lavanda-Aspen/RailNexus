#pragma once

#include <string>
#include <iostream>
#include "../Lib/Vector.hpp"
#include "../Lib/SAC.hpp"
#include "../Lib/Stack.hpp"
#include "../Lib/PriorityQueue.hpp"
#include "../Lib/HashMap.hpp"
#include "data.hpp"
#include "TicketManager.hpp"
#include <iomanip>




namespace SeatManager {
    void print_seat_data(size_t trip_id, std::fstream& trip_file, Vector<Vector<char>>& bucket_seat, Vector<Vector<size_t>>& bucket_rc) {
        trip_file.clear();
        trip_file.seekg(trip_id * sizeof(Trip), std::ios::beg);

        Trip trip_data;
        trip_file.read(reinterpret_cast<char*>(&trip_data), sizeof(Trip));
        
        size_t from = std::stoull(trip_data.from);
        size_t to = std::stoull(trip_data.to);
        size_t price = std::stoull(trip_data.price);
        size_t minute = std::stoull(trip_data.minute);
        size_t hour = minute / 60;
        size_t rows = bucket_rc[trip_id][0];
        size_t cols = bucket_rc[trip_id][1];

        std::cout << "\nTrip id: " << trip_id << " | route: " << from << " -> " << to << " | price: " << price << " | time: " << std::setw(2) << hour << ":" << std::setw(2) << std::setfill('0') << minute % 60 << "\n" << std::endl;

        std::cout << "   ";
        for (size_t c = 0; c < cols; c++) {
            std::cout << "  " <<  std::setw(2) << c;
        }
        std::cout << "\n   ";
        for (size_t c = 0; c < cols; c++) {
            std::cout << "----";
        }

        for (size_t r = 0; r < rows; r++) {
            std::cout << "\n" << std::setw(2) << r << " | ";
            for (size_t c = 0; c < cols; c++) {
                char status = 'x';
                if (bucket_seat[trip_id][r * cols + c] == '0') status = ' ';

                std::cout << "[" << status << "] ";
            }
        }
        std::cout << "\n\n";
    }

    void cli_book(std::string& cmd, HashMap<std::string, Ticket>& Bucket_ticket, Stack<edge>& Stack_trip, Vector<Vector<size_t>>& Bucket_rc,Vector<Vector<char>>& Bucket_seat, Vector<Vector<PriorityQueue<Customer>>>& Bucket_customer, Stack<std::string>& Stack_ticket, Stack<size_t>& Stack_seat) {
        if (cmd != "book") return;

        size_t trip_id = Stack_trip.top().trip_id;

        size_t row; size_t col; size_t money;
        std::cin >> row; std::cin >> col; std::cin >> money;
        if (money < Stack_trip.top().price) {
            std::cout << "you have to pay " << Stack_trip.top().price << "K\n";
            Stack_trip.pop();
            return;
        }

        if (row >= Bucket_rc[trip_id][0] || col >= Bucket_rc[trip_id][1]) {
            std::cout << "row and col is out of index\n";
            Stack_trip.pop();
            return;
        }

        std::cout << "Your Name: "; 
        std::string user_name; std::cin >> user_name;

        while (user_name.length() > MAX_NAME_LENGTH) {
            std::cout << "\nError! your name length is too long!\n";
            std::cout << "Your Name: "; 
            std::string user_name; std::cin >> user_name;
        }

        size_t pos = row * Bucket_rc[trip_id][1] + col;
        char status = Bucket_seat[trip_id][pos];

        if (status == '0') {
            TicketManager::place_ticket(Bucket_ticket, trip_id, row, col, user_name, Bucket_rc, Bucket_seat, Stack_ticket);
            Stack_seat.push(pos);
            return;
        }

        if (Bucket_customer[trip_id][pos].isFull()) {
            std::cout << "this seat is already full! pls choose anther :(\n";
            Stack_trip.pop();
            return;
        }

        std::cout << "you have been added to the waiting seats\n";
        Bucket_customer[trip_id][pos].enqueue({user_name, money, trip_id, row, col});
        Stack_seat.push(pos);   
    }

  void cli_pick(std::string cmd, Vector<Vector<edge>>& Bucket, size_t start, std::fstream& trip_file, Vector<Vector<char>>& Bucket_seat, Vector<Vector<size_t>>& Bucket_rc, HashMap<std::string, Ticket>& Bucket_ticket, Vector<Vector<PriorityQueue<Customer>>>& Bucket_customer, Stack<std::string>& Stack_ticket) {
        if (cmd != "pick") return;

        size_t arg; std::cin >> arg;

        if (Bucket.size() == 0) {
            std::cerr << "You must use cmd: from <station A> to <station B> <type> before using cmd pick" << std::endl;
            return;
        }

        if (arg >= Bucket.size()) return;

        Vector<edge> route_picked = Bucket[arg];

        Stack<edge> Stack_trip;
        Stack<size_t> Stack_seat;


        while (Stack_trip.size() < route_picked.size()) {
            Stack_trip.push(route_picked[Stack_trip.size()]);

            print_seat_data(Stack_trip.top().trip_id, trip_file, Bucket_seat, Bucket_rc);

            std::cout << "Enter: ";
            std::string cmd; std::cin >> cmd;

            while (cmd != "undo" && cmd != "book") {
                std::cout << "Error syntax!\nEnter: ";
                std::cin >> cmd;
            }

            if (cmd == "undo") {
                if (Stack_trip.size() <= 1) return;

                Stack_trip.pop();
                size_t trip_id = Stack_trip.top().trip_id;
                Stack_trip.pop();

                Customer gus;


                if (!Bucket_customer[trip_id][Stack_seat.top()].isEmpty()) {
                    Bucket_customer[trip_id][Stack_seat.top()].dequeue(gus);
                    Stack_seat.pop();
                    continue;
                }

                Bucket_seat[trip_id][Stack_seat.top()] = '0';
                Bucket_ticket.remove(Stack_ticket.top());

                Stack_ticket.pop();
                Stack_seat.pop();
            }

            cli_book(cmd, Bucket_ticket, Stack_trip, Bucket_rc, Bucket_seat, Bucket_customer, Stack_ticket, Stack_seat);
        }
    }


}