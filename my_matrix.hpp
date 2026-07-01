#pragma once
#include <map>
#include <utility>
class MyMatrix
{
public:
    class CellProxy;

    class RowProxy
    {
    public:
        RowProxy(MyMatrix& m, int x) : m_matrix(m), m_x(x)
        {
        }
        CellProxy operator[](int y);
    private:
        MyMatrix& m_matrix;
        int m_x;
    };

    class CellProxy
    {
    public:
        CellProxy(MyMatrix& m, int x, int y) : m_matrix(m), m_x(x), m_y(y)
        {
        }
        CellProxy& operator=(int value)
        {
            if (value == 0)
            {
                m_matrix.m_data.erase({ m_x, m_y });
            }
            else
            {
                m_matrix.m_data[{m_x, m_y}] = value;
            }
            return *this;
        }

        operator int() const
        {
            auto it = m_matrix.m_data.find({ m_x, m_y });
            if (it != m_matrix.m_data.end())
            {
                return it->second;
            }
            return 0;
        }

    private:
        MyMatrix& m_matrix;
        int m_x;
        int m_y;
    };

public:
    MyMatrix() = default;
    ~MyMatrix() = default;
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
        Iterator(std::map<std::pair<int, int>, int>::const_iterator i) : it(i)
        {
        }

        auto operator*() const
        {
            return std::make_tuple(it->first.first, it->first.second, it->second);
        }

        Iterator& operator++()
        {
            ++it;
            return *this;
        }

        bool operator!=(const Iterator& other) const
        {
            return it != other.it;
        }

    private:
        std::map<std::pair<int, int>, int>::const_iterator it;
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

inline MyMatrix::CellProxy MyMatrix::RowProxy::operator[](int y)
{
    return CellProxy(m_matrix, m_x, y);
}