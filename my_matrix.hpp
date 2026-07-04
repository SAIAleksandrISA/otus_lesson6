#pragma once
#include <map>
#include <utility>

template <typename T,T defValue>

class Matrix
{
public:
    class CellProxy;

    class RowProxy
    {
    public:
        RowProxy(Matrix& m, int x) : m_matrix(m), m_x(x)
        {
        }

        CellProxy operator[](int y);

    private:
        Matrix& m_matrix;
        int m_x;
    };

    class CellProxy
    {
    public:
        CellProxy(Matrix& m, int x, int y) : m_matrix(m), m_x(x), m_y(y)
        {
        }

        CellProxy& operator=(const T& value)
        {
            if (value == defValue)
            {
                m_matrix.m_data.erase({ m_x, m_y });
            }
            else
            {
                m_matrix.m_data[{ m_x, m_y }] = value;
            }
            return *this;
        }

        operator T() const
        {
            auto it = m_matrix.m_data.find({ m_x, m_y });
            if (it != m_matrix.m_data.end())
            {
                return it->second;
            }
            return defValue;
        }

    private:
        Matrix& m_matrix;
        int m_x;
        int m_y;
    };

public:
    Matrix() = default;
    ~Matrix() = default;
public:
    size_t size() const
    {
        return m_data.size();
    }
    RowProxy operator[](int x)
    {
        return RowProxy(*this, x);
    }
public:
    class Iterator
    {
    public:
        Iterator(typename std::map<std::pair<int, int>, T>::const_iterator it) : m_it(it)
        {
        }

        auto operator*() const
        {
            return std::make_tuple(m_it->first.first, m_it->first.second, m_it->second);
        }

        Iterator& operator++()
        {
            ++m_it;
            return *this;
        }

        bool operator!=(const Iterator& other) const
        {
            return m_it != other.m_it;
        }

    private:
        typename std::map<std::pair<int, int>, T>::const_iterator m_it;
    };

    Iterator begin() const
    {
        return Iterator(m_data.begin());
    }

    Iterator end() const
    {
        return Iterator(m_data.end());
    }

private:
    std::map<std::pair<int, int>, int> m_data;
};

template <typename T, T defValue>
inline typename Matrix<T, defValue>::CellProxy Matrix<T, defValue>::RowProxy::operator[](int y)
{
    return CellProxy(m_matrix, m_x, y);
}
