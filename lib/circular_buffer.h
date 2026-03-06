// #include "circular_buffer_iterator.h"
#include <cstddef>
#include <memory>

template<typename T, bool Extendable = false, typename Allocator = std::allocator<T>>
class circular_buffer {
public:
	// class circular_buffer_iterator<bool isConst>;

	using value_type      = T;
	using pointer         = T*;
	using const_pointer   = const T*;
	using reference       = T&;
	using const_reference = const T&;
	// using iterator = circular_buffer_iterator<false>;
	// using const_iterator = circular_buffer_iterator<true>;
	using difference_type = std::ptrdiff_t;
	using size_type       = std::size_t;
	using allocator_type  = Allocator;
	using traits          = std::allocator_traits<Allocator>;

private:
	size_type real_index(size_type logical_index) {
		return (head_ + logical_index) % capacity_;
	}

public:
    circular_buffer(size_t capacity)
	: head_(0), size_(0)
	, capacity_(capacity)
	, alloc_() {
		data_ = traits::allocate(alloc_, capacity_);
	}
	
    ~circular_buffer() {
		if (data_) {
			traits::deallocate(alloc_, data_, capacity_);

			for (size_type i = 0; i < size_; i++) {
				traits::destroy(data_ + real_index(i));				
			}
		}
	}

	size_type size() const noexcept { return size_; };
	size_type capacity() const noexcept { return capacity_; };
	bool empty() const noexcept { return size_ == 0; };

	size_type head() const noexcept { return real_index(head_); };
	size_type tail() const noexcept { return real_index(head_ + size_ - 1); };

private:
	T* data_;
	size_type head_;
	size_type size_;
	size_type capacity_;

	allocator_type alloc_;
};
