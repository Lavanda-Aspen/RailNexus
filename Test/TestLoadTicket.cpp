#include <iostream>
#include <fstream>
#include <string>
#include "../Module/data.hpp"

int main() {
    std::fstream ticket_file("../DataBase/Ticket.txt", std::ios::in | std::ios::binary);
    if (!ticket_file.is_open()) {
        ticket_file.open("DataBase/Ticket.txt", std::ios::in | std::ios::binary);
    }

    if (!ticket_file.is_open()) {
        std::cout << "Loi: Khong mo duoc file Ticket.txt!\n";
        return 1;
    }

    Ticket sample;
    std::string sample_id = "";
    if (ticket_file.read(reinterpret_cast<char*>(&sample), sizeof(sample))) {
        sample_id = sample.ticket_id;
    }

    HashMap<std::string, Ticket> Bucket_ticket(1009);
    data::load_ticket(ticket_file, Bucket_ticket);
    ticket_file.close();

    std::cout << "Tong so ve da nap vao Bucket_ticket: " << Bucket_ticket.size() << "\n";

    // Test 1: Tìm mã vé có thật
    Ticket result;
    if (!sample_id.empty() && Bucket_ticket.get(sample_id, result)) {
        std::cout << "Tim thay ve: " << result.ticket_id 
                  << " | Khach hang: " << result.name << "\n";
    } else {
        std::cout << "Khong tim thay ve mau!\n";
    }

    // Test 2: Tìm mã vé không tồn tại
    if (!Bucket_ticket.get("VE999999999", result)) {
        std::cout << "Khong tim thay ma ve VE999999999\n";
    }

    return 0;
}