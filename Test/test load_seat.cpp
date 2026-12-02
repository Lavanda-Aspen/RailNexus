#include <iostream>
#include <fstream>
#include "../Module/data.hpp"
#include "../Lib/Vector.hpp"

int main() {
    std::fstream seat_file("../DataBase/Seat.txt", std::ios::in | std::ios::binary);

    if (!seat_file.is_open()) std::cout << "?";

    Vector<Vector<char>> bucket_seat;
    Vector<Vector<size_t>> bucket_rc;

    data::load_seat(bucket_seat, bucket_rc, seat_file);

    for (size_t i = 0; i < 3; i++) {
        bucket_seat[i].show();
    }


    seat_file.close();


    return 0;
}