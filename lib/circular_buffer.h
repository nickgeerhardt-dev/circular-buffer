// #include "circular_buffer_iterator.h"
#include <cstddef>
#include <memory>

template<typename T, bool Extendable = false, typename Allocator = std::allocator<T>>
class circular_buffer {
public:
	// class circular_buffer_iterator<bool isConst>;

	using value_type      = T;
	using reference       = T&;
	using const_reference = const T&;
	// using iterator = circular_buffer_iterator<false>;
	// using const_iterator = circular_buffer_iterator<true>;
	using difference_type = std::ptrdiff_t;
	using size_type       = std::size_t;

    circular_buffer(size_t capacity)
	: head_(0), size_(0)
	, capacity_(capacity)
	, extendable_(Extendable)
	, alloc_() {
		// Later with allocate
		data_ = new T[capacity_];
	}

    ~circular_buffer() {
		// Later with deallocate
		if (data_) delete[] data_;
	}

	size_type size() const noexcept { return size_; };
	size_type capasity() const noexcept { return capacity_; };
	bool empty() const noexcept { return size_ == 0; };

	size_type head() const noexcept { return head_; };
	size_type tail() const noexcept { return head_ + size_ - 1; };
private:
	T* data_;
	size_type head_;
	size_type size_;
	size_type capacity_;

	bool extendable_;
	Allocator alloc_;
};
