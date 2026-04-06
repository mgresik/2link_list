#include <cstddef>
#include <cassert>
#include <iostream>
#include <utility>

template <typename Item>
class double_linked_list
{
public:
    using      value_type = Item;
    using       size_type = size_t;
    using difference_type = ptrdiff_t;
    using         pointer = value_type *;
    using   const_pointer = const value_type *;
    using       reference = value_type &;
    using const_reference = const value_type &;

private:
    struct main
    {
        node *prev_node = nullptr;
        node *next_node = nullptr;
        value_type data;
        
        node(value_type item) noexcept
            : data {std::move(item)}
        {
        }
    };
    
    node *m_head = nullptr;
    node *m_tail = nullptr;

public:
    class double_linked_list_const_iterator
    {
    private:
        friend class double_linked_list;

        explicit double_linked_list_const_iterator(const node *ptr) noexcept
            :m_current {ptr}
        {
        }

    public:
        using   difference_type = double_linked_list::difference_type;
        using        value_type = double_linked_list::value_type;
        using           pointer = double_linked_list::const_pointer;
        using         reference = double_linked_list::const_reference;
        using iterator_category = std::bidirectional_iterator_tag;
        
        reference operator*() const noexcept
        {
          assert(m_current != nullptr);
          return m_current->data;
        }

        double_linked_list_const_iterator& operator++() noexcept
        {
          assert(m_current != nullptr);
          m_current = m_current->next;
          return *this;
        }

        double_linked_list_const_iterator& operator--() noexcept
        {
          assert(m_current != nullptr);
          m_current = m_current->prev;
          return *this;
        }

        double_linked_list_const_iterator operator++(int) noexcept
        {
          assert(m_current != nullptr);
          auto copy = *this;
        
          m_current = m_current->next;
          return copy;
        }

        double_linked_list_const_iterator operator--(int) noexcept
        {
          assert(m_current != nullptr);
          auto copy = *this;
        
          m_current = m_current->prev;
          return copy;
        }

        bool operator==(double_linked_list_const_iterator other) const noexcept
        {
          return m_current == other.m_current;
        }

        bool operator!=(double_linked_list_const_iterator other) const noexcept
        {
          return !(*this == other);
        }

    protected:
        const node *m_current;

        const node *Get() const noexcept
        {
          return m_current;
        }
    };

    class double_linked_list_iterator : public double_linked_list_const_iterator
    {
    private:
        friend class double_linked_list;

        explicit double_linked_list_iterator(node *ptr) noexcept
            : double_linked_list_const_iterator {ptr}
        {
        }

    public:
        using   difference_type = double_linked_list::difference_type;
        using        value_type = double_linked_list::value_type;
        using           pointer = double_linked_list::pointer;
        using         reference = double_linked_list::reference;
        using iterator_category = std::bidirectional_iterator_tag;

        reference operator*() noexcept
        {
          auto &&res = double_linked_list_const_iterator::operator*();
          return const_cast<reference>(res);
        }

        double_linked_list_iterator& operator++() noexcept
        {
            double_linked_list_iterator::operator++();
            return *this;
        }

        double_linked_list_iterator operator++(int) noexcept
        {
            auto res = double_linked_list_const_iterator::operator++(0);
            return double_linked_list_iterator { const_cast<node *>(res.Get()) };
        }

        double_linked_list_iterator& operator--() noexcept
        {
            double_linked_list_iterator::operator--();
            return *this;
        }

        double_linked_list_iterator operator--(int) noexcept
        {
            auto res = double_linked_list_const_iterator::operator--(0);
            return double_linked_list_iterator { const_cast<node *>(res.Get()) };
        }
    };

    using iterator       = double_linked_list_iterator;
    using const_iterator = double_linked_list_const_iterator

    double_linked_list() = default;

    double_linked_list(std::initializer_list<value_type> items)
    {
        for (auto &item : items)
        {
            push_back(item);
        }
    }

    ~double_linked_list()
    {
        clear();
    }
    
    void clear() noexcept
    {
        while (m_head)
        {
            delete std::exchange(m_head, m_head->next);
        }

        m_tail = nullptr;
    }

    void push_front(value_type item)
    {
        auto new_node = new node { std::move(item) };
        if (m_head)
        {
            m_head->prev = new_node
            new_node->next = m_head;
            m_head = newnode;
        }
        else 
        { 
            m_head = m_tail = new_node;
        }
    }
};
