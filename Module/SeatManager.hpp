#pragma once

#include <string>
#include <iostream>
#include "../Lib/Vector.hpp"
#include "../Lib/SAC.hpp"
#include <iomanip>




namespace SeatManager {
    void print_seat_data(size_t trip_id, std::fstream& trip_file, Vector<Vector<char>>& bucket_seat, Vector<Vector<size_t>>& bucket_rc) {
        trip_file.seekg((trip_id - 1) * (sizeof(Trip) + 1), std::ios::beg);

        Trip trip_data;
        trip_file.read(reinterpret_cast<char*>(&trip_data), sizeof(Trip) + 1);
        
        size_t from = std::stoull(trip_data.from);
        size_t to = std::stoull(trip_data.to);
        size_t price = std::stoull(trip_data.price);
        size_t minute = std::stoull(trip_data.minute);
        size_t hour = minute / 60;
        size_t rows = bucket_rc[trip_id - 1][0];
        size_t cols = bucket_rc[trip_id - 1][1];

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
                if (bucket_seat[trip_id - 1][r * rows + c] == '0') status = ' ';

                std::cout << "[" << status << "] ";
            }
        }
    }

    void cli_pick(std::string cmd, Vector<Vector<edge>>& Bucket, Vector<edge>& current_route, size_t start)  {
        if (cmd != "pick") return;

        size_t arg; std::cin >> arg;

        if (Bucket.size() == 0) {
            std::cerr << "You must use cmd: from <station A> to <station B> <type> before using cmd pick" << std::endl;
            return;
        }

        if (arg >= Bucket.size()) return;

        current_route.clear();
        current_route = Bucket[arg];

        std::cout << "You have pick route: " << start;
        for (size_t i = 0; i < current_route.size(); i++) {
            std::cout << " -> " << current_route[i].to;
        }

        std::cout << '\n';
    }


}