#pragma once
#include <forward_list>
#include <functional>

// Custom stack ADT that allows insertion at any position
// Can also access elements at any position
// Implemented using SLL
template <typename D>
class DirectAccessStack
{
    std::forward_list<D> stack;

    std::function<void(D &)> cleanup_func;

public:
    DirectAccessStack(std::function<void(D &)> cleanup_func = nullptr);

    DirectAccessStack(const DirectAccessStack &other);

    DirectAccessStack<D> &operator=(const DirectAccessStack &other);

    void push(const D &data);

    const D &top() const;

    void pop(int n = 1);

    // index 0 is the top
    const D &at(size_t index) const;

    bool empty() const;

    size_t size() const;

    bool has(const D &data) const;

    bool has_only(const std::vector<D> &data) const;

    // Before = closer to the top
    bool insert_before(const D &data, const D &before);

    // NOTE: Returns empty vector if element is not found on the stack, regardless of include_element
    std::vector<D> elements_before_first(const D &element, bool include_element = false) const;

    auto begin() const;

    auto end() const;

    void reverse();

    bool clear();

    ~DirectAccessStack() = default;
};

#include "../templates/DirectAccessStack.tpp"
