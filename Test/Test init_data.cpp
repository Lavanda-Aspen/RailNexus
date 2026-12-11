#include <iostream>
#include <fstream>
#include "../Module/data.hpp"

int main() {
    std::fstream trip_file("../DataBase/Trip.txt", std::ios::out | std::ios::trunc | std::ios::binary);
    std::fstream seat_file("../DataBase/Seat.txt", std::ios::out | std::ios::trunc | std::ios::binary);
    std::fstream ticket_file("../DataBase/Ticket.txt", std::ios::out | std::ios::trunc | std::ios::binary);

    const char* sample_names[] = {
        "Nguyen Van An", "Tran Thi Binh", "Le Hoang Cuong", "Pham Minh Dung",
        "Hoang Thu Ha", "Vu Duc Huy", "Dang Ngoc Lan", "Bui Quang Minh",
        "Do Thanh Nam", "Ngo Mai Phuong", "Duong Tuan Anh", "Ly Thu Trang",
        "Trinh Quang Khai", "Phan Thao Vy", "Vo Dinh Trong", "Ngo Gia Bao"
    };
    size_t total_names = sizeof(sample_names) / sizeof(sample_names[0]);

    data::init_data(trip_file, seat_file, ticket_file, sample_names, total_names);

    seat_file.close();
    ticket_file.close();
}