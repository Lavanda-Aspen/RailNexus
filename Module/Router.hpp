#pragma once
#include <iostream>
#include <string>
#include<chrono>
#include "../Lib/SAC.hpp"
#include "../Lib/DFS.hpp"
#include "../Lib/BFS.hpp"
#include "../Lib/Dijkstra.hpp"
namespace router {
    void cli_from_to(
        const std::string cmd,
        Vector<Vector<edge>>& Bucket,
        Vector<Vector<edge>>& graph,
        size_t& start
    ) {
        if (cmd != "from") return;

        size_t station_A;
        size_t station_B;
        std::string cmd1;
        std::string type;

        std::cin >> station_A;
        std::cin >> cmd1;
        std::cin >> station_B;
        std::cin >> type;

        if (station_A >= TOTAL_STATION ||
            station_B >= TOTAL_STATION ||
            cmd1 != "to") {

            std::cout << "Invalid station\n";
            return;
        }

        if (station_A == station_B) {
            std::cout << "you already at station " << station_A << "!\n";
            return;
        }

        start = station_A;

        DFS(type, station_A, station_B, Bucket, graph);
        BFS(type, station_A, station_B, Bucket, graph);
        Dijkstra(type, station_A, station_B, Bucket, graph);
    }
    struct RouteItem {
        Vector<edge> path;
        size_t primary_cost;
        size_t secondary_cost;
    };

    inline bool compare_route(const RouteItem& a, const RouteItem& b) {
        if (a.primary_cost != b.primary_cost) return a.primary_cost < b.primary_cost;
        if (a.secondary_cost != b.secondary_cost) return a.secondary_cost < b.secondary_cost;
        return const_cast<Vector<edge>&>(a.path).size() < const_cast<Vector<edge>&>(b.path).size();
    }

    inline void merge_routes(Vector<RouteItem>& arr, size_t left, size_t mid, size_t right) {
        size_t n1 = mid - left + 1;
        size_t n2 = right - mid;

        Vector<RouteItem> L(n1), R(n2);
        for (size_t i = 0; i < n1; i++) L.push_back(arr[left + i]);
        for (size_t j = 0; j < n2; j++) R.push_back(arr[mid + 1 + j]);

        size_t i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (compare_route(L[i], R[j])) {
                arr[k++] = L[i++];
            } else {
                arr[k++] = R[j++];
            }
        }
        while (i < n1) arr[k++] = L[i++];
        while (j < n2) arr[k++] = R[j++];
    }

    inline void merge_sort_routes(Vector<RouteItem>& arr, size_t left, size_t right) {
        if (left >= right) return;
        size_t mid = left + (right - left) / 2;
        merge_sort_routes(arr, left, mid);
        merge_sort_routes(arr, mid + 1, right);
        merge_routes(arr, left, mid, right);
    }

    inline void cli_sort(const std::string cmd, Vector<Vector<edge>>& Bucket, size_t start) {
        if (cmd != "sort") return;

        std::string type;
        std::cin >> type;

        if (type != "price" && type != "time") {
            std::cout << "Invalid sort type! Use: sort <price|time>\n";
            return;
        }
        if (Bucket.size() == 0) {
            std::cout << "Bucket is empty! Run 'from <A> to <B> <type>' first.\n";
            return;
        }

        auto s = std::chrono::steady_clock::now();
        bool by_price = (type == "price");

        Vector<RouteItem> items(Bucket.size());
        for (size_t i = 0; i < Bucket.size(); i++) {
            size_t total_price = 0, total_time = 0;
            for (size_t j = 0; j < Bucket[i].size(); j++) {
                total_price += Bucket[i][j].price;
                total_time += Bucket[i][j].time;
            }
            items.push_back({
                Bucket[i],
                by_price ? total_price : total_time,
                by_price ? total_time : total_price
            });
        }

        merge_sort_routes(items, 0, items.size() - 1);

        for (size_t i = 0; i < items.size(); i++) {
            Bucket[i] = items[i].path;
            std::cout << i << "> " << start;
            for (size_t j = 0; j < Bucket[i].size(); j++) {
                std::cout << " -> " << Bucket[i][j].to;
            }
            size_t p = by_price ? items[i].primary_cost : items[i].secondary_cost;
            size_t t = by_price ? items[i].secondary_cost : items[i].primary_cost;
            std::cout << " | Price: " << p << " K | Time: " << t << " mins\n";
        }

        auto e = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(e - s);
        std::cout << "Sort (" << type << "): " << ms.count() << " ms\n";
    }
}
