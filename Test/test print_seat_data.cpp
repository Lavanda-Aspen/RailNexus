#include <iostream>
#include <fstream>
#include "../Module/data.hpp"
#include "../Lib/Vector.hpp"
#include "../Module/SeatManager.hpp"

int main() {
    std::fstream seat_file("../DataBase/Seat.txt", std::ios::in | std::ios::binary);
    std::fstream trip_file("../DataBase/Trip.txt", std::ios::in | std::ios::binary);

    if (!trip_file.is_open()) std::cout << "?";

    Vector<Vector<char>> bucket_seat;
    Vector<Vector<size_t>> bucket_rc;

    data::load_seat(bucket_seat, bucket_rc, seat_file);
    
    std::cout << "Enter trip id: ";
    size_t trip_id; std::cin >> trip_id;


    SeatManager::print_seat_data(trip_id, trip_file, bucket_seat, bucket_rc);


    seat_file.close();
    trip_file.close();


    return 0;
}