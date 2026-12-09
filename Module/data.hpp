#pragma once

#include <fstream>
#include <ctime>
#include <cstring>
#include <cstdio>
#include <chrono>
#include "../Lib/SAC.hpp"
#include "../Lib/Vector.hpp"
#include "../Lib/HashMap.hpp"
#include "../Lib/PriorityQueue.hpp"

void init_seat_cells(std::fstream& seat_file, Seat& seat_data, size_t rows, size_t cols, std::fstream& ticket_file, Ticket& ticket_data, const char* names[], size_t total_names) {
    size_t size = rows * cols;
    for (size_t i = 0; i < size; i++) {
        if (rand() % 100 > 30) {
            seat_file.write("0", 1);
            size_t r = (i / cols);
            size_t c = (i % cols);

            snprintf(ticket_data.ticket_id, sizeof(ticket_data.ticket_id), "VE%s%01zu%02zu", seat_data.trip_id, r, c);

            memset(ticket_data.name, 0, sizeof(ticket_data.name));
            snprintf(ticket_data.name, sizeof(ticket_data.name), "%s", names[rand() % total_names]);

            ticket_file.write(reinterpret_cast<const char*>(&ticket_data), sizeof(ticket_data));
        } else {
            seat_file.write("1", 1);
        }
    }
    seat_file.write("\0\n", 2);
}

namespace data {
    void init_data(std::fstream& trip_file, std::fstream& seat_file, std::fstream& ticket_file, const char* names[], size_t total_names) {
        auto start = std::chrono::steady_clock::now();

        std::srand(std::time(0));

        trip_file.seekp(0, std::ios::beg);
        seat_file.seekp(0, std::ios::beg);

        Trip trip_data;
        Seat seat_data;
        Ticket ticket_data;
        size_t trip_id = 0;

        for (size_t from = 0; from < TOTAL_STATION; from++) {
            for (size_t to = 0; to < TOTAL_STATION; to++) {

                if (from == to) continue;

                if (rand() % TOTAL_STATION > NEIGHBOUR) continue;
                
                snprintf(trip_data.trip_id, 7, "%06zu", trip_id);
                snprintf(trip_data.from, 6, "%05zu", from);
                snprintf(trip_data.to, 6, "%05zu", to);

                size_t minute = (rand() % 12 + 1) * 60;
                size_t price = (rand() % 91) * 10 + 50;

                snprintf(trip_data.minute, 4, "%03zu", minute);
                snprintf(trip_data.price, 4, "%03zu", price);
                
                trip_file.write(reinterpret_cast<const char*>(&trip_data), sizeof(trip_data));

                snprintf(seat_data.trip_id, 7, "%06zu", trip_id++);

                size_t rows = rand() % (MAX_ROWS - MIN_ROWS) + MIN_ROWS;
                size_t cols = rand() % (MAX_COLS - MIN_COLS) + MIN_COLS;

                snprintf(seat_data.rows, 2, "%01zu", rows);
                snprintf(seat_data.cols, 3, "%02zu", cols);

                seat_file.write(reinterpret_cast<const char*>(&seat_data), sizeof(seat_data));
                init_seat_cells(seat_file, seat_data, rows, cols, ticket_file, ticket_data, names, total_names);
            }
        }

        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "init_data: " << ms.count() << " ms\n"; 
    }

    void load_graph(std::fstream& trip_file, Vector<Vector<edge>>& graph) {
        auto start = std::chrono::steady_clock::now();

        trip_file.clear();
        trip_file.seekg(0, std::ios::beg);
        Trip trip_data;
        edge E;

        while (trip_file.read(reinterpret_cast<char*>(&trip_data), 28)) {
            E.to = std::stoull(trip_data.to);
            E.time = std::stoull(trip_data.minute);
            E.price = std::stoull(trip_data.price);
            E.trip_id =std::stoull(trip_data.trip_id);

            size_t from = std::stoull(trip_data.from);

            if (graph.size() == from + 1) {
                graph[from].push_back(E);
            } else {
                Vector<edge> temp;
                temp.push_back(E);
                graph.push_back(temp);
            }   
        }

        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "load_graph: " << ms.count() << " ms\n"; 
    }

    void load_seat(Vector<Vector<char>>& bucket_seat, Vector<Vector<size_t>>& bucket_rc, std::fstream& seat_file) {
        auto start = std::chrono::steady_clock::now();

        seat_file.seekg(0, std::ios::beg);
        Seat seat_data;

        while (seat_file.read(reinterpret_cast<char*>(&seat_data), sizeof(Seat))) {
            size_t rows = std::stoull(seat_data.rows);
            size_t cols = std::stoull(seat_data.cols);


            Vector<char> pocket_seat;
            Vector<size_t> pocket_rc; pocket_rc.push_back(rows); pocket_rc.push_back(cols);
            char status;

            for (size_t i = 0; i < rows * cols; i++) {
                seat_file.get(status);
                pocket_seat.push_back(status);
            }

            bucket_seat.push_back(pocket_seat);
            bucket_rc.push_back(pocket_rc);

            seat_file.seekg(2, std::ios::cur);
        }

        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "load_seat: " << ms.count() << " ms\n"; 
    }

    void load_ticket(std::fstream& ticket_file, HashMap<std::string, Ticket>& Bucket_ticket) {
        auto start = std::chrono::steady_clock::now();

        ticket_file.clear();
        ticket_file.seekg(0, std::ios::beg);

        Ticket ticket_data;
        while (ticket_file.read(reinterpret_cast<char*>(&ticket_data), sizeof(ticket_data))) {
            Bucket_ticket.put(std::string(ticket_data.ticket_id), ticket_data);
        }

        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "load_ticket: " << ms.count() << " ms\n"; 
    }

    void init_Bucket_customer(Vector<Vector<PriorityQueue<Customer>>>& Bucket_customer, Vector<Vector<size_t>>& Bucket_rc) {

        auto start = std::chrono::steady_clock::now();
        Bucket_customer.expand(Bucket_rc.size());

        for (size_t i = 0; i < Bucket_customer.size(); i++) {
            Vector<PriorityQueue<Customer>> trip;
            trip.expand(Bucket_rc[i][0] * Bucket_rc[i][1]);
            Bucket_customer[i].expand(Bucket_rc[i][0] * Bucket_rc[i][1]);
            
            for (size_t j = 0; j < Bucket_rc[i][0] * Bucket_rc[i][1]; j++) {
                PriorityQueue<Customer> Q(MAX_WAITING_CUSTOMER);
                trip[j] = Q; 
            }
            Bucket_customer[i] = trip;
        }

        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "init_Bucket_customer: " << ms.count() << " ms\n"; 
    }
}

