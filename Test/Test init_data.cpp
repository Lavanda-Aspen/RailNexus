#include <iostream>
#include <fstream>
#include "../Module/data.hpp"

int main() {
    std::fstream trip_file("../DataBase/Trip.txt");
    std::fstream seat_file("../DataBase/Seat.txt");

    data::init_data(trip_file, seat_file);

    trip_file.close();
    seat_file.close();
}