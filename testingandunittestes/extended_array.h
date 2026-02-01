#pragma once
#include <utility>
#include <initializer_list>
#include <vector>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <typeinfo>

template <typename T>
class ExtArray
{
private:
    std::vector<T> extended_array;
    size_t _size;

public:
    ExtArray() : _size(0) {}

    ExtArray(std::initializer_list<T> l) : extended_array(l)
    {
        _size = l.size();
    }

    ExtArray(int size) : _size(size)
    {
        if (size < 0)
            throw std::invalid_argument("Size cannot be negative");
        extended_array.resize(_size);
    }

    T& operator[](size_t index)
    {
        if (index >= _size)
            throw std::out_of_range("Index out of range");
        return extended_array[index];
    }

    const T& operator[](size_t index) const
    {
        if (index >= _size)
            throw std::out_of_range("Index out of range");
        return extended_array[index];
    }

    size_t size() const
    {
        return _size;
    }

    bool empty() const
    {
        return _size == 0;
    }

    double mean() const
    {
        if (_size == 0)
            return 0.0;

        double sum = 0;

        for (size_t i = 0; i < _size; i++)
            sum += extended_array[i];

        return sum / _size;
    }

    double mean(size_t start, size_t end) const
    {
        if (start >= end)
            throw std::invalid_argument("Start index must be less than end index");

        if (end > _size)
            throw std::out_of_range("End index out of range");

        if (start >= _size)
            throw std::out_of_range("Start index out of range");

        double sum = 0;
        size_t count = 0;

        for (size_t i = start; i < end; i++)
        {
            sum += extended_array[i];
            count++;
        }

        return sum / count;
    }

    double median() const
    {
        if (_size == 0)
            return 0.0;

        std::vector<T> temp_array;

        std::copy(extended_array.begin(), extended_array.end(), std::back_inserter(temp_array));
        std::sort(temp_array.begin(), temp_array.end());

        if (_size % 2 == 1)
            return static_cast<double>(temp_array[_size / 2]);
        else
            return static_cast<double>(temp_array[(_size / 2) - 1] + temp_array[_size / 2]) / 2;
    }

    std::pair<T, int> mode() const
    {
        if (_size == 0)
            return std::pair<T, int>(T(), 0);

        T val = extended_array[0];
        int max = 0;

        for (size_t i = 0; i < _size; i++)
        {
            int current = 0;
     
            for (size_t j = 0; j < _size; j++)
            {
                if (extended_array[j] == extended_array[i])
                    current++;
            }

            if (current > max ||
                (current == max && extended_array[i] > val))
            {
                max = current;
                val = extended_array[i];
            }
        }

        return std::pair<T, int>(val, max);
    }

    size_t check_sum() const
    {
        if (typeid(T) != typeid(bool) && typeid(T) != typeid(int))
            throw std::bad_typeid();

        if (typeid(T) == typeid(int)
            ) {
            for (size_t i = 0; i < _size; i++) 
            {
                if (extended_array[i] != 0 && extended_array[i] != 1)
                    throw std::logic_error("Integer array must contain only 0 or 1 values");
            }
        }

        size_t count = 0;

        for (size_t i = 0; i < _size; i++) 
        {
            if (extended_array[i] == static_cast<T>(1) || extended_array[i] == static_cast<T>(true))
                count++;
        }

        return count;
    }
};