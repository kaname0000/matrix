#include <iostream>
#include <algorithm>
#include <vector>
#include <exception>
#include "Vector.hpp"

using namespace std;

template <typename K>
void print_Vector(const Vector<K>& v, std::ostream& os = std::cout)
{
    const std::size_t n = v.size();
    os << '[';
    for (std::size_t i = 0; i < n; ++i)
    {
        if (i > 0)
            os << ", ";
        os << v.data()[i];
    }
    os << "]\n";
}

int main()
{
    try
    {
        Vector<int> a(3), b(3);
        for(int i=0;i<3;i++)a.data()[i]=i,b.data()[i]=i+10;
        Vector<int> c=a.add(b);
        print_Vector(a);
        print_Vector(b);
        print_Vector(c);
    }
    catch (const exception& e)
    {
        cout << e.what() << '\n';
    }
    return 0;
}