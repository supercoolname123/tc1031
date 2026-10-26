#include "Tracker.h"
#include <fstream>
#include <sstream>

bool Tracker::is_new(std::string ip)
{
    for (int i = 0; i < unique_ips.size(); i++) {
        if (unique_ips[i] == ip) {
            return false;
        }
    }
    return true;
}

std::string Tracker::get_unparsed_ip(std::string line)
{
    std::istringstream stream(line);

    std::string unparsed_ip;
    stream >> unparsed_ip >> unparsed_ip;
    return unparsed_ip;
}

void Tracker::increase_key_of(std::string ip)
{
    IP temp = *(new IP(ip));
    Entry e = heap.findValue([&](Entry e){
        return e.get_ip() == temp;
    });

    heap.deleteValue(e);
    e.increase_key();
    heap.insert(e);
}

Tracker::Tracker(std::string file_path)
{
    std::ifstream accessed_file(file_path);
    if (!accessed_file.is_open()) {
        std::cerr << "Error: Could not open the file!" << std::endl;
    }

    std::string line;
    while (std::getline(accessed_file, line)) {
        std::string unparsed_ip = get_unparsed_ip(line);
        if (is_new(unparsed_ip)) {
            unique_ips.push_back(unparsed_ip);
            heap.insert(*(new Entry(unparsed_ip)));
        }
        else {
            increase_key_of(unparsed_ip);
        }
    }

    accessed_file.close();
}
