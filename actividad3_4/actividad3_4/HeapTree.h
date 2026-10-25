#pragma once
#include <vector>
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
			throw std::out_of_range("(deleteAt): index out of range");
		}

		int lastIndex = data.size() - 1;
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
		siftUp(data.size() - 1);
	}

	void deleteValue(valueType &v) {
		int k = findIndex(v);

		if (k == -1) {
			throw std::runtime_error("(deleteValue): Couldn't find the item to delete.");
		}

		deleteAt(k);
	}

	const valueType& peek() const {
		if (data.empty()) throw std::out_of_range("(peek): heap is empty");
		return data[0];
	}

	valueType extractMax() {
		if (data.empty()) throw std::out_of_range("(extractMax): heap is empty");
		valueType max = data[0];
		deleteAt(0);
		return max;
	}
};

