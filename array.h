#pragma once
#include <iostream>
#include <concepts>
#include <memory>
#include <assert.h>
#include <utility>

template <class T>
concept Arrayable = std::is_default_constructible_v<T> && 
                   (std::is_move_constructible_v<T> || std::is_copy_constructible_v<T>);

template <Arrayable T>
class Array
{
private:
    size_t _size;
    size_t _capacity;
    std::shared_ptr<T[]> _array;

public:
    Array() : _size(0), _capacity(0), _array{nullptr}
    {
        std::cout << "Default constructor" << std::endl;
    }

    Array(const std::initializer_list<T> &t)
    {
        std::cout << "Initializer list constructor" << std::endl;
        _capacity = t.size();
        _size = t.size();
        _array = std::shared_ptr<T[]>(new T[_capacity]);
        size_t i{0};
        for (auto &c : t)
            _array[i++] = c;
    }

    Array(const Array &other)
    {
        std::cout << "Copy constructor" << std::endl;
        _size = other._size;
        _capacity = other._capacity;
        _array = std::shared_ptr<T[]>(new T[_capacity]);

        for (size_t i{0}; i < _size; ++i)
            _array[i] = other._array[i];
    }

    Array(Array &&other) noexcept
    {
        std::cout << "Move constructor" << std::endl;
        _size = other._size;
        _capacity = other._capacity;
        _array = std::move(other._array);

        other._size = 0;
        other._capacity = 0;
        other._array = nullptr;
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            _size = other._size;
            _capacity = other._capacity;
            _array = std::shared_ptr<T[]>(new T[_capacity]);
            for (size_t i = 0; i < _size; ++i) {
                _array[i] = other._array[i];
            }
        }
        return *this;
    }

    Array& operator=(Array&& other) noexcept {
        if (this != &other) {
            _size = other._size;
            _capacity = other._capacity;
            _array = std::move(other._array);
            
            other._size = 0;
            other._capacity = 0;
            other._array = nullptr;
        }
        return *this;
    }

    void reserve(size_t new_capacity) {
        if (new_capacity <= _capacity) return;
        
        std::shared_ptr<T[]> new_array(new T[new_capacity]);
        for (size_t i = 0; i < _size; ++i) {
            new_array[i] = std::move(_array[i]);
        }
        _array = std::move(new_array);
        _capacity = new_capacity;
    }

    void push_back(const T& value) {
        if (_size >= _capacity) {
            reserve(_capacity == 0 ? 1 : _capacity * 2);
        }
        _array[_size++] = value;
    }

    void push_back(T&& value) {
        if (_size >= _capacity) {
            reserve(_capacity == 0 ? 1 : _capacity * 2);
        }
        _array[_size++] = std::move(value);
    }

    void remove(size_t index) {
        assert(index < _size);
        for (size_t i = index; i < _size - 1; ++i) {
            _array[i] = std::move(_array[i + 1]);
        }
        --_size;
    }

    T& operator[](size_t index){
        assert(index < _size);
        return _array[index];
    }

    const T& operator[](size_t index) const {
        assert(index < _size);
        return _array[index];
    }

    size_t size() const { return _size; }
    size_t capacity() const { return _capacity; }

    ~Array() noexcept {
        std::cout << "destructor: " << (_array ? "has array" : "no array") << std::endl;
    }
};