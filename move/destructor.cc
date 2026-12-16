#include <iostream>
#include <utility>

struct A
{
  A() = default;

  A(const A &)
  {
    std::cout << "A: copy-ctor\n";
  }

  A &operator=(const A &)
  {
    std::cout << "A: copy-assign\n";
    return *this;
  }
  
  A(A &&)
  {
    std::cout << "A: move-ctor\n";
  }

  A &operator=(A &&)
  {
    std::cout << "A: move-assign\n";
    return *this;
  }
};

struct B: A
{
  B() = default;
  // ~B() = default;
};

int main()
{
  B b1;
  B b2(b1);
  B b3(std::move(b1));
  b2 = b1;
  b2 = std::move(b1);
}
