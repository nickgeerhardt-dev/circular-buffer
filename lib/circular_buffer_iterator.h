#pragma once
#include <cstddef>
#include <iterator>

template<typename T, bool Extendable, typename Allocator>
class circular_buffer;

template<typename U, bool Extendable = false, typename Allocator = std::allocator<U>>
class const_circular_buffer_iterator {
public:

    using value_type        = U;
    using pointer           = const U*;
    using reference         = const U&;
    using size_type         = std::size_t;
    using difference_type   = std::ptrdiff_t;
    using iterator_category = std::random_access_iterator_tag;

public:
    const_circular_buffer_iterator(const circular_buffer<U, Extendable, Allocator>* container, size_type index)
        : container_(container), index_(index) {}

    ~const_circular_buffer_iterator() = default;

    reference operator*() const {
        return (*container_)[container_->real_index(index_)];
    }

    pointer operator->() const {
        return &(**this);
    }

    reference operator[](difference_type value) const {
        return (*container_)[container_->real_index(index_ + value)];
    }

    const_circular_buffer_iterator operator+(difference_type value) const {
        return const_circular_buffer_iterator(container_, index_ + value);
    }

    friend const_circular_buffer_iterator operator+(difference_type value, const const_circular_buffer_iterator& it) {
        return it + value;
    }

    const_circular_buffer_iterator operator-(difference_type value) const {
        return const_circular_buffer_iterator(container_, index_ - value);
    }

    difference_type operator-(const const_circular_buffer_iterator& other) const {
        return index_ - other.index_;
    }

    const_circular_buffer_iterator& operator+=(difference_type value) {
        index_ += value;
        return *this;
    }

    const_circular_buffer_iterator& operator-=(difference_type value) {
        index_ -= value;
        return *this;
    }

    const_circular_buffer_iterator& operator++() {
        ++index_;
        return *this;
    }

    const_circular_buffer_iterator operator++(int) {
        auto tmp = *this;
        ++index_;
        return tmp;
    }

    const_circular_buffer_iterator& operator--() {
        --index_;
        return *this;
    }

    const_circular_buffer_iterator operator--(int) {
        auto tmp = *this;
        --index_;
        return tmp;
    }

    bool operator==(const const_circular_buffer_iterator& other) const {
        return container_ == other.container_ && index_ == other.index_;
    }

    bool operator!=(const const_circular_buffer_iterator& other) const {
        return !(*this == other);
    }

    bool operator<(const const_circular_buffer_iterator& other) const {
        return container_ == other.container_ && index_ < other.index_;
    }

    bool operator>(const const_circular_buffer_iterator& other) const {
        return container_ == other.container_ && index_ > other.index_;
    }

    bool operator<=(const const_circular_buffer_iterator& other) const {
        return !(*this > other);
    }

    bool operator>=(const const_circular_buffer_iterator& other) const {
        return !(*this < other);
    }

private:
    template<typename, bool, typename>
    friend class circular_buffer;

    const circular_buffer<U, Extendable, Allocator>* container_;
    size_type index_;
};

template<typename U, bool Extendable = false, typename Allocator = std::allocator<U>>
class circular_buffer_iterator {
public:

	using value_type        = U;
	using pointer           = U*;
	using reference         = U&;
	using size_type         = std::size_t;
	using difference_type   = std::ptrdiff_t;
	using iterator_category = std::random_access_iterator_tag;

public:
	circular_buffer_iterator(circular_buffer<U, Extendable, Allocator>* container, size_type index)
	: container_(container), index_(index) {};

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

	operator const_circular_buffer_iterator<U, Extendable, Allocator>() {
		return const_circular_buffer_iterator<U, Extendable, Allocator>(container_, index_);
	}

private:

	template<typename, bool, typename>
    friend class circular_buffer;

    circular_buffer<U, Extendable, Allocator>* container_;
    size_type index_;
};

