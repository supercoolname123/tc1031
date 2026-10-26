#include "Entry.h"
#include <iostream>
#include <sstream>

bool IP::is_octeto_valid(int octeto)
{
    return octeto >= 0 && octeto <= 999;
}

IP::IP()
{
    octeto1 = 0;
    octeto2 = 0;
    octeto3 = 0;
    octeto4 = 0;
}

IP::IP(std::string unparsed)
{
    std::istringstream stream(unparsed);

    std::string octeto;
    std::getline(stream, octeto, '.');
    octeto1 = std::stoi(octeto);
    std::getline(stream, octeto, '.');
    octeto2 = std::stoi(octeto);
    std::getline(stream, octeto, '.');
    octeto3 = std::stoi(octeto);
    std::getline(stream, octeto, '.');
    octeto4 = std::stoi(octeto);
    is_ip_valid(this);
}

bool IP::is_ip_valid(IP* ip)
{
    bool all_octetos_valid = is_octeto_valid(ip->octeto1) && is_octeto_valid(ip->octeto2) && is_octeto_valid(ip->octeto3) && is_octeto_valid(ip->octeto4);
    if (!all_octetos_valid) {
        throw std::range_error("IP " + ip->getFullIP() + " is not valid, all octects must be whithin 0 and 999");
    }
    return true;
}

const std::string IP::getFullIP()
{
    return std::to_string(octeto1) + "." + std::to_string(octeto2) + "." + std::to_string(octeto3) + "." + std::to_string(octeto4);
}

const bool IP::operator<(const IP& o) const
{
    if (octeto1 < o.octeto1) return true;
    else if (octeto2 < o.octeto2 && octeto1 == o.octeto1) return true;
    else if (octeto3 < o.octeto3 && octeto2 == o.octeto2 && octeto1 == o.octeto1) return true;
    else if (octeto4 < o.octeto4 && octeto3 == o.octeto3 && octeto2 == o.octeto2 && octeto1 == o.octeto1) return true;
    else {
        return false;
    }
}

const bool IP::operator>(const IP& o) const
{
    return  o < *this;
}

const bool IP::operator==(const IP& o) const
{
    return octeto1 == o.octeto1 && octeto2 == o.octeto2 && octeto3 == o.octeto3 && octeto4 == o.octeto4;
}

const bool IP::operator>=(const IP& o) const
{
    return !(*this < o);
}

const bool IP::operator<=(const IP& o) const
{
    return !(*this > o);
}

const bool IP::operator!=(const IP& o) const
{
    return !(*this == o);
}

const bool Entry::operator<(const Entry& other) const
{
    return ((*this).key < other.key);
}

const bool Entry::operator==(const Entry& other) const
{
    IP* lhs = this->ip;
    IP* rhs = other.ip;
    return (*lhs == *rhs);
}

const bool Entry::operator>(const Entry& other) const
{
    return ((*this).key > other.key);
}

int Entry::get_key()
{
    return key;
}

IP Entry::get_ip()
{
    return *ip;
}

void Entry::increase_key()
{
    key++;
}

Entry::Entry()
{
    key = 0;
    ip = new IP();
}

Entry::Entry(std::string new_entry)
{
    key = 1;
    ip = new IP(new_entry);
}
