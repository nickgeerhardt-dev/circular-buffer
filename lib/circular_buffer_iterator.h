#include <cstddef>
#include <iterator>
#include <memory>
#include <type_traits>

template<typename T, bool Extendable = false, typename Allocator = std::allocator<T>>
class circular_buffer;

template<typename U>
class circular_buffer_iterator {
public:

	using value_type        = U;
	using pointer           = U*;
	using reference         = U&;
	using size_type         = std::size_t;
	using difference_type   = std::ptrdiff_t;
	using iterator_category = std::random_access_iterator_tag;

public:
	circular_buffer_iterator(circular_buffer<std::remove_const_t<U>>* container, size_type index)
	: container_(container), index_(index) {};

    circular_buffer_iterator(const circular_buffer<std::remove_const_t<U>>* container, size_type index)
        : container_(const_cast<circular_buffer<std::remove_const_t<U>>*>(container)), index_(index) {}

    template<typename V = U,
             typename = std::enable_if_t<std::is_const_v<V>>>
    circular_buffer_iterator(const circular_buffer_iterator<std::remove_const_t<U>>& other)
        : container_(other.container_), index_(other.index_) {}

	~circular_buffer_iterator() = default;
	
	reference operator*() const {
		return (*container_)[index_];
	}

	pointer operator->() const {
		return &(**this);
	}

	reference operator[](difference_type value) const {
		return (*container_)[index_ + value];
	}

	// it + number
	circular_buffer_iterator operator+(difference_type value) const {
		return circular_buffer_iterator(container_, index_ + value);
	}	

	// number + it
	friend circular_buffer_iterator operator+(difference_type value, const circular_buffer_iterator& it) {
		return it + value;
	}

	// it - it
	difference_type operator-(const circular_buffer_iterator& other) const {
		return index_ - other.index_;
	}	

	// it - number
	circular_buffer_iterator operator-(difference_type value) const {
		return circular_buffer_iterator(container_, index_ - value);
	}

	// it += number
	circular_buffer_iterator& operator+=(difference_type value) {
		index_ += value;
		return *this;
	}

	// it -= number
	circular_buffer_iterator& operator-=(difference_type value) {
		index_ -= value;
		return *this;
	}

	// it++
	circular_buffer_iterator& operator++() {
		++index_;	
		return *this;
	}

	// ++it
	circular_buffer_iterator operator++(int) {
		auto tmp = *this;
		++index_;
		return tmp;
	}

	// it--
	circular_buffer_iterator& operator--() {
		--index_;	
		return *this;
	}

	// --it
	circular_buffer_iterator operator--(int) {
		auto tmp = *this;
		--index_;
		return tmp;
	}

	bool operator==(const circular_buffer_iterator<U>& other) const {
		return container_ == other.container_ && index_ == other.index_;
	}

	bool operator!=(const circular_buffer_iterator<U>& other) const {
		return !((*this) == other);
	}

	bool operator<(const circular_buffer_iterator<U>& other) const {
		return container_ == other.container_ && index_ < other.index_;
	}

	bool operator>(const circular_buffer_iterator<U>& other) const {
		return container_ == other.container_ && index_ > other.index_;
	}

	bool operator<=(const circular_buffer_iterator<U>& other) const {
		return !((*this) > other);
	}

	bool operator>=(const circular_buffer_iterator<U>& other) const {
		return !((*this) < other);
	}

private:

	template<typename, bool, typename>
    friend class circular_buffer;

    circular_buffer<std::remove_const_t<U>>* container_;
    size_type index_;
};
