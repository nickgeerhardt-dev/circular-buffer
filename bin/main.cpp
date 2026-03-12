#include <iostream>
#include <circular_buffer.h>

int main() {
    circular_buffer<int, true> cb = {1, 2, 3, 4, 5};
    cb.resize(7, 6);

	std::cout << "size: " << cb.size() << '\n';
	std::cout << "capacity: " << cb.capacity() << '\n';

	for (int i = 0; i < cb.size(); i++) {
		std::cout << cb[i] << ' ';
	}

    return 0;
}
