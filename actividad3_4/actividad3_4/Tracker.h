#pragma once
#include "HeapTree.h"
#include "Entry.h"

class Tracker
{
private:
	std::vector<std::string> unique_ips;
	HeapTree<Entry> heap;

	bool is_new(std::string);
	std::string get_unparsed_ip(std::string);
	void increase_key_of(std::string);
public:
	Tracker(std::string);

	Entry operator[](size_t i) {
		if (i > heap.get_size()) {
			throw std::exception("(operator[]): Index out of range");
		}
		return heap.get(i);
	}

	std::string get_entry_string(int i) {
		Entry e = heap.get(i);
		return "key: " + std::to_string(e.get_key()) + ", ip: " + e.get_ip().getFullIP();
	}

	void printHeap() {
		heap.levelByLevelTraversal();
	}
};

