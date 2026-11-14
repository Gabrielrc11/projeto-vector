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

  /// Random access iterator that allows reading and modifying the vector's elements.
  /*!
   * The iterator wraps a raw pointer to an element stored in the vector.
   */
  class iterator {
  public:
    using iterator_category = std::random_access_iterator_tag;  //!< Iterator category.
    using value_type = T;                                       //!< The value type.
    using difference_type = std::ptrdiff_t;                     //!< Distance between iterators.
    using pointer = T*;                                         //!< Pointer to an element.
    using reference = T&;                                       //!< Reference to an element.

    /// Builds an iterator pointing to the given address.
    /*!
     * \param ptr Pointer to the element the iterator will point to (default: nullptr).
     */
    iterator(pointer ptr = nullptr) : m_ptr{ ptr } {}

    /// Accesses the element pointed by the iterator.
    /*!
     * \return A reference to the pointed element.
     */
    reference operator*() const { return *m_ptr; }
    /// Accesses a member of the element pointed by the iterator.
    /*!
     * \return A pointer to the pointed element.
     */
    pointer operator->() const { return m_ptr; }

    /// Pre-increment: advances the iterator one position (++it).
    /*!
     * \return A reference to the iterator after the increment.
     */
    iterator& operator++() { ++m_ptr; return *this; }                         // ++it
    /// Post-increment: advances the iterator one position (it++).
    /*!
     * \return A copy of the iterator before the increment.
     */
    iterator operator++(int) { iterator tmp{ *this }; ++m_ptr; return tmp; }  // it++
    /// Pre-decrement: moves the iterator one position back (--it).
    /*!
     * \return A reference to the iterator after the decrement.
     */
    iterator& operator--() { --m_ptr; return *this; }
    /// Post-decrement: moves the iterator one position back (it--).
    /*!
     * \return A copy of the iterator before the decrement.
     */
    iterator operator--(int) { iterator tmp{ *this }; --m_ptr; return tmp; }

    /// Advances the iterator \p n positions.
    /*!
     * \param n Number of positions to advance.
     * \return A reference to the updated iterator.
     */
    iterator& operator+=(difference_type n) { m_ptr += n; return *this; }
    /// Moves the iterator \p n positions back.
    /*!
     * \param n Number of positions to move back.
     * \return A reference to the updated iterator.
     */
    iterator& operator-=(difference_type n) { m_ptr -= n; return *this; }
    /// Returns a new iterator \p n positions ahead.
    /*!
     * \param n Number of positions to advance.
     * \return An iterator pointing \p n positions after the current one.
     */
    iterator operator+(difference_type n) const { return iterator{ m_ptr + n }; }
    /// Returns a new iterator \p n positions behind.
    /*!
     * \param n Number of positions to move back.
     * \return An iterator pointing \p n positions before the current one.
     */
    iterator operator-(difference_type n) const { return iterator{ m_ptr - n }; }
    /// Computes the distance between two iterators.
    /*!
     * \param other The iterator to compare against.
     * \return The number of elements between \p other and this iterator.
     */
    difference_type operator-(const iterator& other) const { return m_ptr - other.m_ptr; }

    /// Checks whether two iterators point to the same element.
    /*!
     * \param other The iterator to compare against.
     * \return true if both point to the same address, false otherwise.
     */
    bool operator==(const iterator& other) const { return m_ptr == other.m_ptr; }
    /// Checks whether two iterators point to different elements.
    /*!
     * \param other The iterator to compare against.
     * \return true if they point to different addresses, false otherwise.
     */
    bool operator!=(const iterator& other) const { return m_ptr != other.m_ptr; }
    /// Checks whether this iterator comes before \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is before \p other.
     */
    bool operator<(const iterator& other) const { return m_ptr < other.m_ptr; }
    /// Checks whether this iterator comes after \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is after \p other.
     */
    bool operator>(const iterator& other) const { return m_ptr > other.m_ptr; }
    /// Checks whether this iterator comes before or is equal to \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is before or equal to \p other.
     */
    bool operator<=(const iterator& other) const { return m_ptr <= other.m_ptr; }
    /// Checks whether this iterator comes after or is equal to \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is after or equal to \p other.
     */
    bool operator>=(const iterator& other) const { return m_ptr >= other.m_ptr; }

    /// Returns a new iterator \p n positions ahead of \p it (n + it).
    /*!
     * \param n Number of positions to advance.
     * \param it The base iterator.
     * \return An iterator pointing \p n positions after \p it.
     */
    friend iterator operator+(difference_type n, const iterator& it) { return iterator{ it.m_ptr + n }; }

  private:
    pointer m_ptr;  //!< Pointer to the current element in the vector.
  };

  /// Random access iterator that allows only reading the vector's elements.
  /*!
   * The const_iterator wraps a pointer to a constant element stored in the vector.
   */
  class const_iterator {
  public:
    using iterator_category = std::random_access_iterator_tag;  //!< Iterator category.
    using value_type = T;                                       //!< The value type.
    using difference_type = std::ptrdiff_t;                     //!< Distance between iterators.
    using pointer = const T*;                                   //!< Pointer to a const element.
    using reference = const T&;                                 //!< Reference to a const element.

    /// Builds a const_iterator pointing to the given address.
    /*!
     * \param ptr Pointer to the element the iterator will point to (default: nullptr).
     */
    const_iterator(pointer ptr = nullptr) : m_ptr{ ptr } {}

    /// Accesses the element pointed by the iterator (read only).
    /*!
     * \return A const reference to the pointed element.
     */
    reference operator*() const { return *m_ptr; }
    /// Accesses a member of the element pointed by the iterator (read only).
    /*!
     * \return A const pointer to the pointed element.
     */
    pointer operator->() const { return m_ptr; }

    /// Pre-increment: advances the iterator one position (++it).
    /*!
     * \return A reference to the iterator after the increment.
     */
    const_iterator& operator++() { ++m_ptr; return *this; }
    /// Post-increment: advances the iterator one position (it++).
    /*!
     * \return A copy of the iterator before the increment.
     */
    const_iterator operator++(int) { const_iterator tmp{ *this }; ++m_ptr; return tmp; }
    /// Pre-decrement: moves the iterator one position back (--it).
    /*!
     * \return A reference to the iterator after the decrement.
     */
    const_iterator& operator--() { --m_ptr; return *this; }
    /// Post-decrement: moves the iterator one position back (it--).
    /*!
     * \return A copy of the iterator before the decrement.
     */
    const_iterator operator--(int) { const_iterator tmp{ *this }; --m_ptr; return tmp; }

    /// Advances the iterator \p n positions.
    /*!
     * \param n Number of positions to advance.
     * \return A reference to the updated iterator.
     */
    const_iterator& operator+=(difference_type n) { m_ptr += n; return *this; }
    /// Moves the iterator \p n positions back.
    /*!
     * \param n Number of positions to move back.
     * \return A reference to the updated iterator.
     */
    const_iterator& operator-=(difference_type n) { m_ptr -= n; return *this; }
    /// Returns a new iterator \p n positions ahead.
    /*!
     * \param n Number of positions to advance.
     * \return A const_iterator pointing \p n positions after the current one.
     */
    const_iterator operator+(difference_type n) const { return const_iterator{ m_ptr + n }; }
    /// Returns a new iterator \p n positions behind.
    /*!
     * \param n Number of positions to move back.
     * \return A const_iterator pointing \p n positions before the current one.
     */
    const_iterator operator-(difference_type n) const { return const_iterator{ m_ptr - n }; }
    /// Computes the distance between two iterators.
    /*!
     * \param other The iterator to compare against.
     * \return The number of elements between \p other and this iterator.
     */
    difference_type operator-(const const_iterator& other) const { return m_ptr - other.m_ptr; }

    /// Checks whether two iterators point to the same element.
    /*!
     * \param other The iterator to compare against.
     * \return true if both point to the same address, false otherwise.
     */
    bool operator==(const const_iterator& other) const { return m_ptr == other.m_ptr; }
    /// Checks whether two iterators point to different elements.
    /*!
     * \param other The iterator to compare against.
     * \return true if they point to different addresses, false otherwise.
     */
    bool operator!=(const const_iterator& other) const { return m_ptr != other.m_ptr; }
    /// Checks whether this iterator comes before \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is before \p other.
     */
    bool operator<(const const_iterator& other) const { return m_ptr < other.m_ptr; }
    /// Checks whether this iterator comes after \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is after \p other.
     */
    bool operator>(const const_iterator& other) const { return m_ptr > other.m_ptr; }
    /// Checks whether this iterator comes before or is equal to \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is before or equal to \p other.
     */
    bool operator<=(const const_iterator& other) const { return m_ptr <= other.m_ptr; }
    /// Checks whether this iterator comes after or is equal to \p other.
    /*!
     * \param other The iterator to compare against.
     * \return true if this iterator is after or equal to \p other.
     */
    bool operator>=(const const_iterator& other) const { return m_ptr >= other.m_ptr; }

    /// Returns a new iterator \p n positions ahead of \p it (n + it).
    /*!
     * \param n Number of positions to advance.
     * \param it The base iterator.
     * \return A const_iterator pointing \p n positions after \p it.
     */
    friend const_iterator operator+(difference_type n, const const_iterator& it) { return const_iterator{ it.m_ptr + n }; }

  private:
    pointer m_ptr;  //!< Pointer to the current element in the vector.
  };

  //=== [I] SPECIAL MEMBERS (6 OF THEM)
  // Constructors: 4 types
  /// Builds a vector with \p cp default-initialized elements.
  /*!
   * \param cp Initial size and capacity of the vector (default: 0).
   */
  explicit vector(size_type cp = 0) {
    m_end = cp;
    m_capacity = cp;
    m_storage = std::make_unique<T[]>(cp); // Allocating memory for the vector.
  }
  /// Copy constructor: builds a vector as a copy of another vector.
  /*!
   * \param il The vector to be copied.
   */
  vector(const vector& il) {
    m_end = il.m_end;
    m_capacity = il.m_capacity;
    m_storage = std::make_unique<T[]>(m_capacity); // Allocating memory for the vector.

   std::copy(il.m_storage.get(), il.m_storage.get() + il.m_end, m_storage.get());
  };
  /// Builds a vector with the elements of an initializer list.
  /*!
   * The size and the capacity of the vector are equal to the list's size.
   * \param il The initializer list whose elements will be copied.
   */
  vector(const std::initializer_list<T>& il) {
    m_end = std::size(il);
    m_capacity = std::size(il);
    m_storage = std::make_unique<T[]>(m_capacity); // Allocating memory for the vector.

    for (size_type i = 0; i < m_end; i++) {
      m_storage[i] = il.begin()[i];
    }
  }
  /// Builds a vector with the elements of the range [first, last).
  /*!
   * \tparam InputItr The type of the input iterator.
   * \param first Iterator to the first element of the range.
   * \param last Iterator past the last element of the range.
   */
  template <typename InputItr>
  vector(InputItr first, InputItr last) {
    m_end = std::distance(first, last);
    m_capacity = m_end;
    m_storage = std::make_unique<T[]>(m_capacity);

    std::copy(first, last, m_storage.get());
  }
  // Destructor
  /// Destroys the vector. The memory is released by the std::unique_ptr.
  virtual ~vector() {}
  // Assignment operator: 2 versions
  /// Copy assignment: replaces the contents with a copy of another vector.
  /*!
   * \param il The vector to be copied.
   * \return A reference to this vector.
   */
  vector& operator=(const vector& il) {
    m_end = il.m_end;
    m_capacity = il.m_capacity;
    m_storage = std::make_unique<T[]>(m_capacity); // Allocating memory for the vector.
    std::copy(il.m_storage.get(), il.m_storage.get() + il.m_end, m_storage.get());

    return *this;
  }
  /// Replaces the contents with the elements of an initializer list.
  /*!
   * \param il The initializer list whose elements will be copied.
   * \return A reference to this vector.
   */
  vector& operator=(std::initializer_list<T> il) {
    m_end = il.size();
    m_capacity = il.size();
    m_storage = std::make_unique<T[]>(m_capacity);
    std::copy(il.begin(), il.end(), m_storage.get());

    return *this;
  }

  //=== [II] ITERATORS
  /// Returns an iterator to the first element of the vector.
  /*!
   * \return An iterator to the first element.
   */
  iterator begin() {
    return m_storage.get();
  };
  /// Returns an iterator past the last element of the vector.
  /*!
   * \return An iterator to the position right after the last element.
   */
  iterator end() {
    return m_storage.get() + m_end;
  };
  /// Returns a const_iterator to the first element of the vector.
  /*!
   * \return A const_iterator to the first element.
   */
  const_iterator cbegin() const {
    return m_storage.get();
  };
  /// Returns a const_iterator past the last element of the vector.
  /*!
   * \return A const_iterator to the position right after the last element.
   */
  const_iterator cend() const {
    return m_storage.get() + m_end;
  };

  // [III] Capacity
  /// Checks whether the vector has no elements.
  /*!
   * \return true if the vector is empty, false otherwise.
   */
  [[nodiscard]] bool empty() const {
    if (m_end == 0) {
      return true;
    }
    return false;
  }
  /// Returns the number of elements in the vector.
  /*!
   * \return The number of elements stored.
   */
  [[nodiscard]] size_type size() const {
    return m_end;
  }
  /// Returns the number of elements the vector can hold without reallocating.
  /*!
   * \return The current storage capacity.
   */
  [[nodiscard]] size_type capacity() const {
    return m_capacity;
  }

  // [IV] Modifiers
  /// Removes all elements from the vector. The capacity is kept.
  void clear() {
    m_end = 0;
  }
  /// Appends a copy of \p value to the end of the vector.
  /*!
   * If the vector is full, the storage is reallocated with a larger capacity.
   * \param value The value to be appended.
   */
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
  /// Removes the last element of the vector.
  /*!
   * \pre The vector must not be empty.
   */
  void pop_back() {
    m_end--;
  }

  // Insert, 6 versions.
  /// Inserts a copy of \p value before \p pos.
  /*!
   * If the vector is full, the storage is reallocated with a larger capacity.
   * \param pos Iterator before which the value will be inserted.
   * \param value The value to be inserted.
   * \return An iterator to the inserted element.
   */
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
  /// Inserts a copy of \p value before \p pos (const_iterator version).
  /*!
   * \param pos Const iterator before which the value will be inserted.
   * \param value The value to be inserted.
   * \return An iterator to the inserted element.
   */
  iterator insert(const_iterator pos, const_reference value) {
    return insert(begin() + (pos - cbegin()), value);
  }
  /// Inserts the elements of the range [first, last) before \p pos.
  /*!
   * If there is not enough room, the storage is reallocated.
   * \tparam InputItr The type of the input iterator.
   * \param pos Iterator before which the elements will be inserted.
   * \param first Iterator to the first element of the range.
   * \param last Iterator past the last element of the range.
   * \return An iterator to the first inserted element.
   */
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
  /// Inserts the elements of the range [first, last) before \p pos (const_iterator version).
  /*!
   * \tparam InputItr The type of the input iterator.
   * \param pos Const iterator before which the elements will be inserted.
   * \param first Iterator to the first element of the range.
   * \param last Iterator past the last element of the range.
   * \return An iterator to the first inserted element.
   */
  template <typename InputItr>
  iterator insert(const_iterator pos, InputItr first, InputItr last) {
    return insert(begin() + (pos - cbegin()), first, last);
  }
  /// Inserts the elements of an initializer list before \p pos.
  /*!
   * If there is not enough room, the storage is reallocated.
   * \param pos Iterator before which the elements will be inserted.
   * \param ilist The initializer list whose elements will be inserted.
   * \return An iterator to the first inserted element.
   */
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
  /// Inserts the elements of an initializer list before \p pos (const_iterator version).
  /*!
   * \param pos Const iterator before which the elements will be inserted.
   * \param ilist The initializer list whose elements will be inserted.
   * \return An iterator to the first inserted element.
   */
  iterator insert(const_iterator pos, const std::initializer_list<value_type>& ilist) {
    return insert(begin() + (pos - cbegin()), ilist);
  }

  /// Increases the capacity of the vector to at least \p capacity.
  /*!
   * If \p capacity is not greater than the current capacity, nothing happens.
   * The size and the elements are preserved.
   * \param capacity The new desired capacity.
   */
  void reserve(size_type capacity) {
    if (capacity > m_capacity) {
      auto new_storage = std::make_unique<T[]>(capacity);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
      m_capacity = capacity;
    }
  };
  /// Reduces the capacity of the vector to match its size.
  /*!
   * Unused memory is released; the elements are preserved.
   */
  void shrink_to_fit() {
    if (m_end < m_capacity) {
      auto new_storage = std::make_unique<T[]>(m_end);
      std::copy(m_storage.get(), m_storage.get() + m_end, new_storage.get());
      m_storage = std::move(new_storage);
      m_capacity = m_end;
    }
  }

  // Assign, 3 versions.
  /// Replaces the contents with \p count copies of \p value.
  /*!
   * \param count The new size of the vector.
   * \param value The value to fill the vector with.
   */
  void assign(size_type count, const_reference value) {
    if (count > m_capacity) {
      m_capacity = count;
      m_storage = std::make_unique<T[]>(m_capacity);
    }
    m_end = count;
    std::fill(m_storage.get(), m_storage.get() + count, value);
  }
  /// Replaces the contents with the elements of an initializer list.
  /*!
   * \param ilist The initializer list whose elements will be copied.
   */
  void assign(const std::initializer_list<T>& ilist) {
    assign(ilist.begin(), ilist.end());
  }
  /// Replaces the contents with the elements of the range [first, last).
  /*!
   * \tparam InputItr The type of the input iterator.
   * \param first Iterator to the first element of the range.
   * \param last Iterator past the last element of the range.
   */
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
  /// Removes the element at \p pos.
  /*!
   * \param pos Iterator to the element to be removed.
   * \return An iterator to the element that followed the removed one.
   */
  iterator erase(iterator pos) {
    std::copy(pos + 1, end(), pos);
    --m_end;
    return pos;
  }
  /// Removes the elements in the range [first, last).
  /*!
   * \param first Iterator to the first element to be removed.
   * \param last Iterator past the last element to be removed.
   * \return An iterator to the element that followed the last removed one.
   */
  iterator erase(iterator first, iterator last) {
    std::copy(last, end(), first);
    m_end = m_end - std::distance(first, last);
    return first;
  }
  /// Removes the element at \p pos (const_iterator version).
  /*!
   * \param pos Const iterator to the element to be removed.
   * \return An iterator to the element that followed the removed one.
   */
  iterator erase(const_iterator pos) {
    std::copy(pos + 1, cend(), pos);
    --m_end;
    return pos;
  }
  /// Removes the elements in the range [first, last) (const_iterator version).
  /*!
   * \param first Const iterator to the first element to be removed.
   * \param last Const iterator past the last element to be removed.
   * \return An iterator to the element that followed the last removed one.
   */
  iterator erase(const_iterator first, const_iterator last) {
    return erase(begin() + (first - cbegin()), begin() + (last - cbegin()));
  }

  // [V] Element access
  /// Accesses the first element of the vector (read only).
  /*!
   * \pre The vector must not be empty.
   * \return A const reference to the first element.
   */
  const_reference front() const {
    return m_storage[0];
  }
  /// Accesses the last element of the vector (read only).
  /*!
   * \pre The vector must not be empty.
   * \return A const reference to the last element.
   */
  const_reference back() const {
    return m_storage[m_end - 1];
  }
  /// Accesses the first element of the vector.
  /*!
   * \pre The vector must not be empty.
   * \return A reference to the first element.
   */
  reference front() {
    return m_storage[0];
  }
  /// Accesses the last element of the vector.
  /*!
   * \pre The vector must not be empty.
   * \return A reference to the last element.
   */
  reference back() {
    return m_storage[m_end - 1];
  }
  /// Accesses the element at \p idx without bounds checking (read only).
  /*!
   * \param idx Index of the element.
   * \return A const reference to the element at \p idx.
   */
  const_reference operator[](size_type idx) const {
    return m_storage[idx];
  }
  /// Accesses the element at \p idx without bounds checking.
  /*!
   * \param idx Index of the element.
   * \return A reference to the element at \p idx.
   */
  reference operator[](size_type idx) {
    return m_storage[idx];
  }
  /// Accesses the element at \p idx with bounds checking (read only).
  /*!
   * \param idx Index of the element.
   * \return A const reference to the element at \p idx.
   * \throw std::out_of_range If \p idx is not less than size().
   */
  const_reference at(size_type idx) const {
    if (idx >= m_end) {
      throw std::out_of_range("Index out of range");
    }
    return m_storage[idx];
  }
  /// Accesses the element at \p idx with bounds checking.
  /*!
   * \param idx Index of the element.
   * \return A reference to the element at \p idx.
   * \throw std::out_of_range If \p idx is not less than size().
   */
  reference at(size_type idx) {
    if (idx >= m_end) {
      throw std::out_of_range("Index out of range");
    }
    return m_storage[idx];
  }
  /// Returns a pointer to the underlying storage array.
  /*!
   * \return A pointer to the first element of the storage.
   */
  pointer data() {
    return m_storage.get();
  }
  /// Returns a const pointer to the underlying storage array.
  /*!
   * \return A const pointer to the first element of the storage.
   */
  const T* data() const {
    return m_storage.get();
  }

  // [VII] Friend functions.
  /// Prints the vector's contents, size and capacity to an output stream.
  /*!
   * All positions up to the capacity are printed; a `|` marks where the
   * valid elements end.
   * \param os The output stream.
   * \param vec The vector to be printed.
   * \return A reference to the output stream.
   */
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

  /// Swaps the contents of two vectors.
  /*!
   * \param first The first vector.
   * \param second The second vector.
   */
  friend void swap(vector<T>& first, vector<T>& second) noexcept {
    // enable ADL
    using std::swap;
    // Swap each member of the class.
    swap(first.m_end, second.m_end);
    swap(first.m_capacity, second.m_capacity);
    swap(first.m_storage, second.m_storage);
  }

private:
  /// Checks whether the vector reached its storage capacity.
  /*!
   * \return true if size() equals capacity(), false otherwise.
   */
  [[nodiscard]] bool full() const {
    return m_end == m_capacity;
  }

  size_type m_end;                  //!< The list's current size.
  size_type m_capacity;             //!< The list's storage capacity.
  std::unique_ptr<T[]> m_storage;   //!< The list's data storage area.
};

// [VI] Operators
/// Checks whether two vectors have the same size and the same elements, in the same order.
/*!
 * \tparam T The type of the elements.
 * \param v1 The first vector.
 * \param v2 The second vector.
 * \return true if the vectors are equal, false otherwise.
 */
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
/// Checks whether two vectors are different.
/*!
 * \tparam T The type of the elements.
 * \param v1 The first vector.
 * \param v2 The second vector.
 * \return true if the vectors are different, false otherwise.
 */
template <typename T>
bool operator!=(const vector<T>& v1, const vector<T>& v2) {
  return !(v1 == v2);
}

}  // namespace sc.

#endif
