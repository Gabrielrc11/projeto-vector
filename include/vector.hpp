#ifndef _VECTOR_HPP_
#define _VECTOR_HPP_

#include <algorithm>         // std::copy, std::equal, std::fill
#include <cassert>           // assert()
#include <iostream>          // std::cout, std::endl
#include <initializer_list>  // std::initializer_list
#include <memory>            // std::unique_ptr
#include <cstddef>           // std::ptrdiff_t
#include <iterator>          // std::random_access_iterator_tag, std::distance

/// Sequence container namespace.
namespace sc {
/// This class implements the ADT list with dynamic array.
/*!
 * sc::vector is a sequence container that encapsulates dynamic size arrays.
 *
 * The elements are stored contiguously, which means that elements can
 * be accessed not only through iterators, but also using offsets to
 * regular pointers to elements.
 * This means that a pointer to an element of a vector may be passed to
 * any function that expects a pointer to an element of an array.
 *
 * \tparam T The type of the elements.
 */
template <typename T>
class vector {
  //=== Aliases
public:
  using size_type = unsigned long;   //!< The size type.
  using value_type = T;              //!< The value type.
  using pointer = value_type*;       //!< Pointer to a value in the container.
  using reference = value_type&;     //!< Reference to a value in the container.
  using const_reference = const T&;  //!< Const ref to a value in the container.

  //!< The iterator, instantiated from a template class.
  class iterator {
  public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    iterator(pointer ptr = nullptr) : m_ptr{ ptr } {}

    reference operator*() const { return *m_ptr; }
    pointer operator->() const { return m_ptr; }

    iterator& operator++() { ++m_ptr; return *this; }                         // ++it
    iterator operator++(int) { iterator tmp{ *this }; ++m_ptr; return tmp; }  // it++
    iterator& operator--() { --m_ptr; return *this; }
    iterator operator--(int) { iterator tmp{ *this }; --m_ptr; return tmp; }

    iterator& operator+=(difference_type n) { m_ptr += n; return *this; }
    iterator& operator-=(difference_type n) { m_ptr -= n; return *this; }
    iterator operator+(difference_type n) const { return iterator{ m_ptr + n }; }
    iterator operator-(difference_type n) const { return iterator{ m_ptr - n }; }
    difference_type operator-(const iterator& other) const { return m_ptr - other.m_ptr; }

    bool operator==(const iterator& other) const { return m_ptr == other.m_ptr; }
    bool operator!=(const iterator& other) const { return m_ptr != other.m_ptr; }
    bool operator<(const iterator& other) const { return m_ptr < other.m_ptr; }
    bool operator>(const iterator& other) const { return m_ptr > other.m_ptr; }
    bool operator<=(const iterator& other) const { return m_ptr <= other.m_ptr; }
    bool operator>=(const iterator& other) const { return m_ptr >= other.m_ptr; }

    friend iterator operator+(difference_type n, const iterator& it) { return iterator{ it.m_ptr + n }; }

  private:
    pointer m_ptr;  //!< Pointer to the current element in the vector.
  };

  //!< The const_iterator, instantiated from a template class.
  class const_iterator {
  public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    const_iterator(pointer ptr = nullptr) : m_ptr{ ptr } {}

    reference operator*() const { return *m_ptr; }
    pointer operator->() const { return m_ptr; }

    const_iterator& operator++() { ++m_ptr; return *this; }
    const_iterator operator++(int) { const_iterator tmp{ *this }; ++m_ptr; return tmp; }
    const_iterator& operator--() { --m_ptr; return *this; }
    const_iterator operator--(int) { const_iterator tmp{ *this }; --m_ptr; return tmp; }

    const_iterator& operator+=(difference_type n) { m_ptr += n; return *this; }
    const_iterator& operator-=(difference_type n) { m_ptr -= n; return *this; }
    const_iterator operator+(difference_type n) const { return const_iterator{ m_ptr + n }; }
    const_iterator operator-(difference_type n) const { return const_iterator{ m_ptr - n }; }
    difference_type operator-(const const_iterator& other) const { return m_ptr - other.m_ptr; }

    bool operator==(const const_iterator& other) const { return m_ptr == other.m_ptr; }
    bool operator!=(const const_iterator& other) const { return m_ptr != other.m_ptr; }
    bool operator<(const const_iterator& other) const { return m_ptr < other.m_ptr; }
    bool operator>(const const_iterator& other) const { return m_ptr > other.m_ptr; }
    bool operator<=(const const_iterator& other) const { return m_ptr <= other.m_ptr; }
    bool operator>=(const const_iterator& other) const { return m_ptr >= other.m_ptr; }

    friend const_iterator operator+(difference_type n, const const_iterator& it) { return const_iterator{ it.m_ptr + n }; }

  private:
    pointer m_ptr;  //!< Pointer to the current element in the vector.
  };

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  // Constructors: 4 types
  explicit vector(size_type cp = 0) {
    m_end = cp;
    m_capacity = cp;
    m_storage = std::make_unique<T[]>(cp); // Allocating memory for the vector.
  }
  vector(const vector& il) {
    m_end = il.m_end;
    m_capacity = il.m_capacity;
    m_storage = std::make_unique<T[]>(m_capacity); // Allocating memory for the vector.

   std::copy(il.m_storage.get(), il.m_storage.get() + il.m_end, m_storage.get());
  };
  vector(const std::initializer_list<T>& il) {
    m_end = std::size(il);
    m_capacity = std::size(il);
    m_storage = std::make_unique<T[]>(m_capacity); // Allocating memory for the vector.

    for (size_type i = 0; i < m_end; i++) {
      m_storage[i] = il.begin()[i];
    }
  }
  template <typename InputItr>
  vector(InputItr first, InputItr last) {
    m_end = std::distance(first, last);
    m_capacity = m_end;
    m_storage = std::make_unique<T[]>(m_capacity);

    std::copy(first, last, m_storage.get());
  }
  // Destructor
  virtual ~vector() {}
  // Assignment operator: 2 versions
  vector& operator=(const vector& il) {
    m_end = il.m_end;
    m_capacity = il.m_capacity;
    m_storage = std::make_unique<T[]>(m_capacity); // Allocating memory for the vector.
    std::copy(il.m_storage.get(), il.m_storage.get() + il.m_end, m_storage.get());

    return *this;
  }
  vector& operator=(std::initializer_list<T> il) {
    m_end = il.size();
    m_capacity = il.size();
    m_storage = std::make_unique<T[]>(m_capacity);
    std::copy(il.begin(), il.end(), m_storage.get());

    return *this;
  }

  //=== [II] ITERATORS
  iterator begin() {
    return m_storage.get();
  };
  iterator end() {
    return m_storage.get() + m_end;
  };
  const_iterator cbegin() const {
    return m_storage.get();
  };
  const_iterator cend() const {
    return m_storage.get() + m_end;
  };

  // [III] Capacity
  [[nodiscard]] bool empty() const {
    if (m_end == 0) {
      return true;
    }
    return false;
  }
  [[nodiscard]] size_type size() const {
    return m_end;
  }
  [[nodiscard]] size_type capacity() const {
    return m_capacity;
  }

  // [IV] Modifiers
  void clear() {
    m_end = 0;
  }
  void push_back(const_reference value) {
    if (m_end == m_capacity) {
      size_type new_capacity = (m_capacity == 0) ? 1 : ++m_capacity;
      m_capacity = new_capacity;

      auto new_storage = std::make_unique<T[]>(new_capacity);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
    }
    m_storage[m_end++] = value;
  }
  void pop_back() {
    m_end--;
  }

  // Insert, 6 versions.
  iterator insert(iterator pos, const_reference value){
    size_type dest = pos - begin();

    if (m_end == m_capacity) {
      size_type new_capacity = (m_capacity == 0) ? 1 : m_capacity + 1;
      m_capacity = new_capacity;

      auto new_storage = std::make_unique<T[]>(new_capacity);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
    }

    pos = begin() + dest;
    std::copy_backward(pos, end(), end() + 1);
    *pos = value;
    ++m_end;
    return pos;
  }
  iterator insert(const_iterator pos, const_reference value) {
    return insert(begin() + (pos - cbegin()), value);
  }
  template <typename InputItr>
  iterator insert(iterator pos, InputItr first, InputItr last) {
    size_type dest = pos - begin();
    size_type count = std::distance(first, last);

    if (m_end + count > m_capacity) {
      size_type new_capacity = (m_capacity == 0) ? count : m_capacity + count;
      m_capacity = new_capacity;

      auto new_storage = std::make_unique<T[]>(new_capacity);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
    }

    pos = begin() + dest;
    std::copy_backward(pos, end(), end() + count);
    std::copy(first, last, pos);
    m_end += count;
    return pos;
  }
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last) {
    return insert(begin() + (pos - cbegin()), first, last);
  }
  iterator insert(iterator pos, const std::initializer_list<value_type>& ilist) {
    size_type dest = pos - begin();
    size_type count = std::size(ilist);

    if (m_end + count > m_capacity) {
      size_type new_capacity = (m_capacity == 0) ? count : m_capacity + count;
      m_capacity = new_capacity;

      auto new_storage = std::make_unique<T[]>(new_capacity);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
    }

    pos = begin() + dest;
    std::copy_backward(pos, end(), end() + count);
    std::copy(ilist.begin(), ilist.end(), pos);
    m_end += count;
    return pos;
  }
  iterator insert(const_iterator pos, const std::initializer_list<value_type>& ilist) {
    return insert(begin() + (pos - cbegin()), ilist);
  }

  void reserve(size_type capacity) {
    if (capacity > m_capacity) {
      auto new_storage = std::make_unique<T[]>(capacity);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
      m_capacity = capacity;
    }
  };
  void shrink_to_fit() {
    if (m_end < m_capacity) {
      auto new_storage = std::make_unique<T[]>(m_end);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
      m_capacity = m_end;
    }
  }

  // Assign, 3 versions.
  void assign(size_type count, const_reference value) {
    if (count > m_capacity) {
      m_capacity = count;
      m_storage = std::make_unique<T[]>(m_capacity);
    }
    m_end = count;
    std::fill(m_storage.get(), m_storage.get() + count, value);
  }
  void assign(const std::initializer_list<T>& ilist) {
    assign(ilist.begin(), ilist.end());
  }
  template <typename InputItr>
  void assign(InputItr first, InputItr last) {
    size_type count = std::distance(first, last);
    if (count > m_capacity) {
      m_capacity = count;
      m_storage = std::make_unique<T[]>(m_capacity);
    }
    std::copy(first, last, m_storage.get());
    m_end = count;
  }

  // Erase, 4 versions.
  iterator erase(iterator pos) {
    std::copy(pos + 1, end(), pos);
    --m_end;
    return pos;
  }
  iterator erase(iterator first, iterator last) {
    std::copy(last, end(), first);
    m_end = m_end - std::distance(first, last);
    return first;
  }
  iterator erase(const_iterator pos) {
    std::copy(pos + 1, cend(), pos);
    --m_end;
    return pos;
  }
  iterator erase(const_iterator first, const_iterator last) {
    return erase(begin() + (first - cbegin()), begin() + (last - cbegin()));
  }

  // [V] Element access
  const_reference front() const {
    return m_storage[0];
  }
  const_reference back() const {
    return m_storage[m_end - 1];
  }
  reference front() {
    return m_storage[0];
  }
  reference back() {
    return m_storage[m_end - 1];
  }
  const_reference operator[](size_type idx) const {
    return m_storage[idx];
  }
  reference operator[](size_type idx) {
    return m_storage[idx];
  }
  const_reference at(size_type idx) const {
    if (idx >= m_end) {
      throw std::out_of_range("Index out of range");
    }
    return m_storage[idx];
  }
  reference at(size_type idx) {
    if (idx >= m_end) {
      throw std::out_of_range("Index out of range");
    }
    return m_storage[idx];
  }
  pointer data() {
    return m_storage.get();
  }
  const T* data() const {
    return m_storage.get();
  }

  // [VII] Friend functions.
  friend std::ostream& operator<<(std::ostream& os, const vector<T>& vec) {
    os << "{ ";
    for (auto i{ 0U }; i < vec.m_capacity; ++i) {
      if (i == vec.m_end) {
        os << "| ";
      }
      os << vec.m_storage[i] << " ";
    }
    os << "}, m_end=" << vec.m_end << ", m_capacity=" << vec.m_capacity;
    return os;
  }

  friend void swap(vector<T>& first, vector<T>& second) noexcept {
    // enable ADL
    using std::swap;
    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_storage, second.m_storage);
  }

private:
  [[nodiscard]] bool full() const {
    return m_end == m_capacity;
  }

  size_type m_end;                  //!< The list's current size.
  size_type m_capacity;             //!< The list's storage capacity.
  std::unique_ptr<T[]> m_storage;   //!< The list's data storage area.
};

// [VI] Operators
template <typename T>
bool operator==(const vector<T>& v1, const vector<T>& v2) {
  if (v1.size() != v2.size()) {
    return false;
  }
  for (auto i = 0u; i < v1.size(); ++i) { // 0u is an unsigned integer literal, which is appropriate for indexing into a vector.
    if (v1[i] != v2[i]) {
      return false;
    }
  }
  return true;
}
template <typename T>
bool operator!=(const vector<T>& v1, const vector<T>& v2) {
  return !(v1 == v2);
}

}  // namespace sc.

#endif
