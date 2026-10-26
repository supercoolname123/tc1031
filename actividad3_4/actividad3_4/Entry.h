#pragma once
#include <string>
#include <iostream>
class IP {
private:
	int octeto1;
	int octeto2;
	int octeto3;
	int octeto4;

	static bool is_octeto_valid(int);
public:
	IP();
	IP(std::string unparsed);
	static bool is_ip_valid(IP*);
	const std::string getFullIP();

	const bool operator<(const IP& other) const;
	const bool operator==(const IP& other) const;
	const bool operator>(const IP& other) const;
	const bool operator>=(const IP& other) const;
	const bool operator<=(const IP& other) const;
	const bool operator!=(const IP& other) const;
};

class Entry
{
private:
	int key;
	IP* ip;

public:
	const bool operator<(const Entry& other) const;
	const bool operator==(const Entry& other) const;
	const bool operator>(const Entry& other) const;
	friend std::ostream& operator<<(std::ostream& os, const Entry& e) {
		os << ("key: " + std::to_string(e.key));
		return os;
	};

	int get_key();
	IP get_ip();
	void increase_key();

	Entry();
	Entry(std::string);


};

