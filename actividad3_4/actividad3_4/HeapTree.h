#pragma once
#include <vector>
#include <exception>
#include <string>
#include <iostream>

template <typename valueType>
class HeapTree
{
private:
	std::vector<valueType> data;

	int parent(int k) {
		return (k - 1) / 2;
	}
	int right(int k) {
		return 2 * k + 2;
	}
	int left(int k) {
		return 2 * k + 1;
	}
	int level(int k) {
		if (k == 0) return 0;
		return level(parent(k)) + 1;
	}

	void swap(valueType &a, valueType &b) {
		valueType temp = a;
		a = b;
		b = temp;
	};
	void siftUp(int k) {
		while (k > 0 && data[k] > data[parent(k)]) {
			swap(data[k], data[parent(k)]);
			k = parent(k);
		}
	}
	void siftDown(int k) {
		while (true) {
			int largest = k;
			int l = left(k);
			int r = right(k);

			if (l < data.size() && data[l] > data[largest]) {
				largest = l;
			} 
			if (r < data.size() && data[r] > data[largest]) {
				largest = r;
			}

			if (largest == k) {
				break;
			}

			swap(data[k], data[largest]);
			k = largest;
		}
	}

	int findIndex(valueType &v) {
		for (int i = 0; i < data.size(); i++) {
			if (data[i] == v) { return i; }
		}
		return -1;
	}

	void deleteAt(int k) {
		if (k < 0 || k >= data.size()) {
			throw std::exception("(deleteAt): index out of range");
		}

		int lastIndex = (int)data.size() - 1;
		valueType removed = data[k];

		if (k == lastIndex) {
			data.pop_back();
			return;
		}

		swap(data[k], data[lastIndex]);
		data.pop_back();

		if (k > 0 && data[k] > data[parent(k)]) {
			siftUp(k);
		}
		else {
			siftDown(k);
		}
	}
	void levelByLevelHelper(int k, std::vector<std::vector<valueType>>& v) {
		if (k >= data.size()) {
			return;
		}

		int currentLevel = level(k);
		if (currentLevel >= v.size()) {
			v.push_back({});
		}
		
		v[currentLevel].push_back(data[k]);
		levelByLevelHelper(left(k), v);
		levelByLevelHelper(right(k), v);
	};

public:
	HeapTree() {
		data = {};
	}
	HeapTree(std::vector<valueType> values) {
		for (int k = 0; k < values.size(); k++) {
			insert(values[k]);
		}
	}

	int get_size() { return data.size(); }
	bool is_empty() { return data.size() == 0; }

	void insert(valueType &v) {
		data.push_back(v);
		siftUp((int)data.size() - 1);
	}

	void deleteValue(valueType v) {
		int k = findIndex(v);

		if (k == -1) {
			throw std::exception("(deleteValue): Couldn't find the item to delete.");
		}

		deleteAt(k);
	}

	void levelByLevelTraversal()
	{
		std::vector<std::vector<valueType>> levels = {};
		levelByLevelHelper(0, levels);

		for (int i = 0; i < levels.size(); i++) {
			std::cout << i << ". ";
			for (int j = 0; j < levels[i].size(); j++) {
				std::cout << levels[i][j] << " ";
			}
			std::cout << std::endl;
		}
	}

	valueType get(int k) {
		return data[k];
	}

	template <typename comparator>
	valueType findValue(comparator condition) {
		for (int k = 0; k < data.size(); k++) {
			if (condition(data[k])) {
				return data[k];
			} 
		}
		throw std::exception("(findValue): Value not found.");
	}
};