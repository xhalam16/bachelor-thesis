/**
 * @file VectorUtils.hpp
 * @brief Header file for the VectorUtils class
 *
 * @author Marek Halamka (xhalam16)
 * @date January 2025
 */

#pragma once
#include <vector>
#include <algorithm>
#include <functional>

/**
 * @class VectorUtils
 *
 * @brief Class for vector utility functions
 *
 * @note It provides various utility functions for vector manipulation
 */
class VectorUtils
{

public:
    template <typename T>
    static inline void reverse_in_place(std::vector<T> &v)
    {
        std::reverse(v.begin(), v.end());
    }

    template <typename T>
    static inline std::vector<T> reverse_copy(const std::vector<T> &v)
    {
        std::vector<T> copy = v;
        reverse_in_place(copy);
        return copy;
    }

    template <typename T>
    static inline bool vector_any(const std::vector<T> &v, std::function<bool(const T &)> predicate)
    {
        return std::any_of(v.begin(), v.end(), predicate);
    }

    template <typename T>
    static inline std::vector<T> filter_until(const std::vector<T> &v, std::function<bool(const T &)> stop, bool include_stop = false)
    {
        std::vector<T> result;
        for (const T &elem : v)
        {
            if (!stop(elem))
            {
                result.push_back(elem);
            }
            else
            {
                if (include_stop)
                {
                    result.push_back(elem);
                }
                break;
            }
        }
        return result;
    }

    template <typename T>
    static inline void merge(std::vector<T> &v1, const std::vector<T> &v2)
    {
        // merges v2 into v1
        v1.insert(v1.end(), v2.begin(), v2.end());
    }

    template <typename T>
    static inline void merge_front(std::vector<T> &v1, const std::vector<T> &v2)
    {
        // merges v2 into v1
        v1.insert(v1.begin(), v2.begin(), v2.end());
    }

    template <typename T>
    static inline void remove_elem(std::vector<T> &v, const T &elem)
    {
        v.erase(std::remove(v.begin(), v.end(), elem), v.end());
    }

    template <typename T>
    static inline bool contains(const std::vector<T> &v, const T &elem)
    {
        return std::find(v.begin(), v.end(), elem) != v.end();
    }

    template <typename T>
    static inline std::vector<T> filter(const std::vector<T> &v, std::function<bool(const T &)> predicate)
    {
        std::vector<T> result;
        std::copy_if(v.begin(), v.end(), std::back_inserter(result), predicate);
        return result;
    }
};
