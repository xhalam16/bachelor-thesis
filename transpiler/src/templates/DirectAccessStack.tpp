/**
 * @file DirectAccessStack.tpp
 * @brief Template implementation for the DirectAccessStack class
 *
 * @author Marek Halamka (xhalam16)
 * @date February 2025
 */

#pragma once

#include "utils/DirectAccessStack.hpp"
#include <iterator>

template <typename D>
DirectAccessStack<D>::DirectAccessStack(const DirectAccessStack &other)
{
    this->stack = other.stack;
    this->cleanup_func = other.cleanup_func;
}

template <typename D>
DirectAccessStack<D> &DirectAccessStack<D>::operator=(const DirectAccessStack &other)
{
    if (this != &other)
    {
        this->stack = other.stack;
    }

    this->cleanup_func = other.cleanup_func;

    return *this;
}

template <typename D>
DirectAccessStack<D>::DirectAccessStack(std::function<void(D &)> cleanup_func) : cleanup_func(cleanup_func)
{
}

template <typename D>
void DirectAccessStack<D>::push(const D &data)
{
    this->stack.push_front(data);
}

template <typename D>
const D &DirectAccessStack<D>::top() const
{
    return this->stack.front();
}

template <typename D>
void DirectAccessStack<D>::pop(int n)
{
    for (int i = 0; i < n; i++)
    {
        if (this->cleanup_func)
        {
            this->cleanup_func(this->stack.front());
        }
        this->stack.pop_front();
    }
}

template <typename D>
const D &DirectAccessStack<D>::at(size_t index) const
{
    auto iterator = this->stack.begin();
    for (size_t i = 0; i < index; i++)
        iterator++;
    return *iterator;
}

template <typename D>
bool DirectAccessStack<D>::empty() const
{
    return this->stack.empty();
}

template <typename D>
size_t DirectAccessStack<D>::size() const
{
    return std::distance(this->stack.begin(), this->stack.end());
}

template <typename D>
bool DirectAccessStack<D>::insert_before(const D &data, const D &before)
{
    auto iterator = stack.begin();
    auto previous_iterator = stack.before_begin();
    while (iterator != stack.end())
    {
        if (*iterator == before)
        {
            stack.insert_after(previous_iterator, data);
            return true;
        }
        previous_iterator = iterator++;
    }

    // Element not found
    return false;
}

template <typename D>
bool DirectAccessStack<D>::has(const D &data) const
{
    return std::find(this->stack.begin(), this->stack.end(), data) != this->stack.end();
}

template <typename D>
bool DirectAccessStack<D>::has_only(const std::vector<D> &data) const
{
    if (this->size() != data.size())
    {
        return false;
    }

    auto iterator = this->stack.begin();
    for (const D &element : data)
    {
        if (*iterator != element)
        {
            return false;
        }
        iterator++;
    }

    return true;
}

template <typename D>
std::vector<D> DirectAccessStack<D>::elements_before_first(const D &element, bool include_element) const
{
    if (!this->has(element))
    {
        return {};
    }

    std::vector<D> elements;
    auto iterator = this->stack.begin();
    while (iterator != this->stack.end())
    {
        if (*iterator != element)
        {
            elements.push_back(*iterator);
        }
        else
        {
            if (include_element)
            {
                elements.push_back(*iterator);
            }
            break;
        }

        iterator++;
    }

    return elements;
}

template <typename D>
auto DirectAccessStack<D>::begin() const
{
    return this->stack.begin();
}

template <typename D>
auto DirectAccessStack<D>::end() const
{
    return this->stack.end();
}

template <typename D>
void DirectAccessStack<D>::reverse()
{
    this->stack.reverse();
}

// returns true so it can be short-circuited
// Like: return should_clear() && clear();
template <typename D>
bool DirectAccessStack<D>::clear()
{

    this->pop(this->size());
    return true;
}
