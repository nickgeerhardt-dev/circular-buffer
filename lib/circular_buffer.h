#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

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

template<typename T, bool Extendable, typename Allocator>
class circular_buffer {
public:

	using value_type      = T;
	using pointer         = T*;
	using const_pointer   = const T*;
	using reference       = T&;
	using const_reference = const T&;
	using iterator        = circular_buffer_iterator<T>;
	using const_iterator  = circular_buffer_iterator<const T>;
	using difference_type = std::ptrdiff_t;
	using size_type       = std::size_t;
	using allocator_type  = Allocator;
	using traits          = std::allocator_traits<Allocator>;

private:

	template<typename>
    friend class circular_buffer_iterator;

	constexpr size_type real_index(size_type logical_index) const noexcept {
		return (head_ + logical_index) % capacity_;
	}

	void Realloc() {
		size_type new_cap = capacity_ * 2;
		pointer new_data = traits::allocate(alloc_, new_cap);
		
		for (size_type i = 0; i < size_; i++) {
			traits::construct(alloc_, new_data + i, std::move((*this)[i]));
			traits::destroy(alloc_, data_ + real_index(i));
		}

		traits::deallocate(alloc_, data_, capacity_);
		capacity_ = new_cap;
		data_ = new_data;	
		head_ = 0;
	}

public:

	explicit circular_buffer()
		: data_(nullptr)
		, head_(0)
		, size_(0)
		, capacity_(0)
		, alloc_() {}

	explicit circular_buffer(const Allocator& alloc)
		: data_(nullptr)
		, head_(0)
		, size_(0)
		, capacity_(0)
		, alloc_(alloc) {}

    explicit circular_buffer(size_t capacity)
		: data_(nullptr)
		, head_(0)
		, size_(0)
		, capacity_(capacity)
		, alloc_() 
	{
		if (capacity_ > 0)
			data_ = traits::allocate(alloc_, capacity_);
	}

    circular_buffer(size_t capacity, const_reference value)
		: data_(nullptr)
		, head_(0)
		, size_(capacity)
		, capacity_(capacity)
		, alloc_() 
	{
		if (capacity_ > 0) {
			data_ = traits::allocate(alloc_, capacity_);

			for (size_type i = 0; i < size_; i++)
				traits::construct(alloc_, data_ + real_index(i), value);
		}
	}
	
	circular_buffer(std::initializer_list<T> list)
		: data_(nullptr)
		, head_(0)
		, size_(list.size())
		, capacity_(list.size())
		, alloc_() 
	{
		if (capacity_ > 0) {
			data_ = traits::allocate(alloc_, capacity_);

			size_type i = 0;
			for (const auto& n : list)
				traits::construct(alloc_, data_ + (i++), n);
		}
	}

	void assign(std::initializer_list<T> list) {
		clear();
		if (list.size() >= capacity_) {
			if constexpr(Extendable) {
				while (list.size() >= capacity_) Realloc();
			} else {
				throw std::overflow_error("[circular_buffer::assign] Not enough capacity");
			}
		}

		size_ = list.size();
		head_ = 0;

		size_type i = 0;
		for (const auto& n : list)
			traits::construct(alloc_, data_ + (i++), n);
	}

	void assign(size_type count, const_reference value) {
		clear();
		if (count >= capacity_) {
			if constexpr(Extendable) {
				while (count >= capacity_) Realloc();
			} else {
				throw std::overflow_error("[circular_buffer::assign] Not enough capacity");
			}
		}

		size_ = count;
		head_ = 0;

		for (size_type i = 0; i < size_; i++)
			traits::construct(alloc_, data_ + real_index(i), value);
	}

    ~circular_buffer() {
		if (data_) {
			for (size_type i = 0; i < size_; i++) {
				traits::destroy(alloc_, data_ + real_index(i));				
			}
			traits::deallocate(alloc_, data_, capacity_);
		}
	}

    circular_buffer(const circular_buffer& other)
		: data_(nullptr)
		, head_(other.head_)
		, size_(other.size_)
		, capacity_(other.capacity_)
		, alloc_(other.alloc_) 
	{
		if (capacity_ > 0) {
			data_ = traits::allocate(alloc_, capacity_);

			for (size_type i = 0; i < size_; i++)
				traits::construct(alloc_, data_ + real_index(i), other[i]);
		}
	}

    circular_buffer(circular_buffer&& other) noexcept 
		: data_(other.data_)
		, head_(other.head_)
		, size_(other.size_)
		, capacity_(other.capacity_)
		, alloc_(std::move(other.alloc_))
	{
		other.data_     = nullptr;
		other.head_     = 0;
		other.size_     = 0;
		other.capacity_ = 0;
	}

	circular_buffer(circular_buffer&& other, const Allocator& alloc) noexcept 
		: data_(nullptr)
		, head_(other.head_)
		, size_(other.size_)
		, capacity_(other.capacity_)
		, alloc_(alloc)
	{
		if (capacity_ > 0) {
			data_ = traits::allocate(alloc_, data_, capacity_);

			for (size_type i = 0; i < size_; i++)
				traits::construct(alloc_, data_ + real_index(i), std::move(other[i]));			
		}
	}
	
	circular_buffer& operator=(const circular_buffer& other) {
		if (this == &other) return *this;
		
		if (data_) {
			for (size_type i = 0; i < size_; i++) {
				traits::destroy(alloc_, data_ + real_index(i));				
			}
			traits::deallocate(alloc_, data_, capacity_);
		}

		head_     = other.head_;
		size_     = other.size_;
		capacity_ = other.capacity_;
		alloc_    = other.alloc_;
		
		if (capacity_ > 0) {
			data_ = traits::allocate(alloc_, capacity_);
			for (size_type i = 0; i < size_; i++)
				traits::construct(alloc_, data_ + real_index(i), other[i]);
		} else {
			data_ = nullptr;
		}

		return *this;
	}

	circular_buffer& operator=(circular_buffer&& other) noexcept {
		if (this == &other) return *this;

		head_     = other.head_;
		size_     = other.size_;
		capacity_ = other.capacity_;
		alloc_    = other.alloc_;

		if (data_) {
			for (size_type i = 0; i < size_; i++)
				traits::destroy(alloc_, data_ + real_index(i));
			traits::deallocate(alloc_, data_, capacity_);
		}
		data_ = other.data_;

		other.head_     = 0;
		other.size_     = 0;
		other.capacity_ = 0;
		other.data_     = nullptr;

		return *this;
	}

	size_type size() const noexcept { return size_; };
	size_type capacity() const noexcept { return capacity_; };
	bool empty() const noexcept { return size_ == 0; };

	reference operator[](size_type logical_index) {
		return data_[real_index(logical_index)];
	}

	const_reference operator[](size_type logical_index) const {
		return data_[real_index(logical_index)];
	}

	reference at(size_type logical_index) {
		if (logical_index >= size_)
			throw std::out_of_range("[circular_buffer::at] Index out of range");
		return data_[real_index(logical_index)];
	}

	const_reference at(size_type logical_index) const {
		if (logical_index >= size_)
			throw std::out_of_range("[circular_buffer::at] Index out of range");
		return data_[real_index(logical_index)];
	}

	size_type head() const noexcept { return head_; }; // first index
	size_type tail() const { // last index
		if (empty()) throw std::out_of_range("[circular_buffer::tail] Container is empty");
		return real_index(size_ - 1);
	}

	reference front() { // first elem 
		if (empty()) throw std::out_of_range("[circular_buffer::front] Container is empty");
		return data_[head_];
	}
	
	reference back() { // last elem 
		if (empty()) throw std::out_of_range("[circular_buffer::back] Container is empty");
		return data_[real_index(size_ - 1)];
	}

	const_reference front() const {
		if (empty()) throw std::out_of_range("[circular_buffer::front] Container is empty");
		return data_[head_]; 
	}

	const_reference back() const {
		if (empty()) throw std::out_of_range("[circular_buffer::back] Container is empty");
		return data_[real_index(size_ - 1)];
	}

	using reverse_iterator = std::reverse_iterator<iterator>;
	using const_reverse_iterator = std::reverse_iterator<const_iterator>;

	iterator begin() noexcept { return iterator(this, 0); }; // first iterator
	iterator end() noexcept { return iterator(this, size_); }; // last iterator
	const_iterator begin() const noexcept { return const_iterator(this, 0); };
	const_iterator end() const noexcept { return const_iterator(this, size_); };

	const_iterator cbegin() const noexcept { return const_iterator(this, 0); };
	const_iterator cend() const noexcept { return const_iterator(this, size_); };
    reverse_iterator rbegin() noexcept { return reverse_iterator(end()); };
    reverse_iterator rend() noexcept {return reverse_iterator(begin()); };

    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); };
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); };
    const_reverse_iterator crbegin() const { return const_reverse_iterator(end()); };
    const_reverse_iterator crend() const { return const_reverse_iterator(begin()); };

	void pop_back() {
		if (empty()) throw std::out_of_range("[circular_buffer::pop_back] Container is empty");
		traits::destroy(alloc_, data_ + real_index(size_ - 1));
		size_--; 
	}

	void pop_front() {
		if (empty()) throw std::out_of_range("[circular_buffer::pop_front] Container is empty");
		traits::destroy(alloc_, data_ + head_);
		head_ = (head_ + 1) % capacity_;
		size_--;
	}

	void push_back(const_reference value) {
		if (size_ >= capacity_) {
			if constexpr(Extendable) {
				Realloc();
			} else {
				pop_front();
			}
		}
		traits::construct(alloc_, data_ + real_index(size_), value);
		size_++;
	}

	void push_front(const_reference value) {
		if (size_ >= capacity_) {
			if constexpr(Extendable) {
				Realloc();
			} else {
				pop_back();
			}
		}
		head_ = (head_ + capacity_ - 1) % capacity_;
		traits::construct(alloc_, data_ + head_, value);
		size_++;
	}

	bool operator==(const circular_buffer& other) {
		if (!(head_ == other.head_
			&& size_ == other.size_ 
			&& capacity_ == other.capacity_))
			return false;

		for (size_type i = 0; i < size_; i++)
			if ((*this)[i] != other[i]) return false;

		return true;
	}

	bool operator!=(const circular_buffer& other) {
		return !(*this == other);
	}
	
	void clear() {
		for (size_type i = 0; i < size_; i++)
			traits::destroy(alloc_, data_ + real_index(i));
		size_ = 0;
		head_ = 0;
	}

	iterator erase(const_iterator pos1, const_iterator pos2) {
		if (pos1 == pos2) return;

		size_type start_index = pos1 - cbegin();
		size_type end_index   = pos2 - cbegin();
		size_type count       = end_index - start_index;

		for (size_type i = 0; i < count; ++i)
			traits::destroy(alloc_, data_ + real_index(start_index + i));

		for (size_type i = start_index; i < size_ - count; ++i)
			(*this)[i] = std::move((*this)[i + count]);

		size_ -= count;
		return iterator(this, start_index);
	}

	iterator erase(const_iterator pos) {
		return erase(pos, pos + 1);
	}

	pointer data() noexcept { return data_; };
	const_pointer data() const noexcept { return data_; };
	
	allocator_type get_allocator() const noexcept { return alloc_; };
	size_type max_size() const { return traits::max_size(alloc_); };

	iterator insert(const_iterator pos, const_reference value) {
		size_type index = pos - cbegin();

		if (size_ >= capacity_) {
			if constexpr(Extendable) Realloc();
			else pop_back();
		}

		for (size_type i = size_; i > index; i--)
			(*this)[i] = std::move((*this)[i - 1]);

		(*this)[index] = value;
		size_++;
		return iterator(this, index);
	}

	iterator insert(const_iterator pos, size_type count, const_reference value) {
		size_type index = pos - cbegin();
		for (size_type i = 0; i < count; i++)
			insert(cbegin() + index + i, value);
		return iterator(this, index);
	}
	
private:

	T* data_;
	size_type head_;
	size_type size_;
	size_type capacity_;

	allocator_type alloc_;
};
