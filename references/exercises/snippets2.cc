#include <cassert>
#include <iostream>
#include <string>
#include <utility>

using namespace std;

void foo(int &)
{
  cout << "lvalue" << endl;
}

void foo(int &&)
{
  cout << "rvalue" << endl;
}

// We have to define the ++ operators for the string as non-member,
// because we can't define them as member functions.
string &operator++(std::string &s)
{
  s += "*";
  return s;
}

string operator++(std::string &s, int)
{
  string copy = s;
  ++s;
  return copy;
}

struct A
{
  string m_name;
  A(const string name): m_name(name)
  {
  }

  // For our type A, we can define the operators as member functions.
  A &operator++() &
  {
    m_name = "++" + m_name;
    return *this;
  }

  A &operator++(int) &
  {
    m_name += "++";
    return *this;
  }

  A &&operator++() &&
  {
    m_name = "**" + m_name;
    return std::move(*this);
  }

  A &&operator++(int) &&
  {
    m_name += "**";
    return std::move(*this);
  }
};

ostream &operator << (ostream &out, const A &a)
{
  out << a.m_name;
  return out;
}

int main()
{
  // Examples for a fundamental type.
  int i = 0;
  // ++i is an lvalue.  We can initialize an lvalue reference that
  // binds to i.
  int &li = ++i;
  ++li;
  assert(li == 2);
  // i++ is an rvalue.  We can initialize an rvalue reference that
  // binds to a temporary object returned by the operator.
  int &&ri = i++;
  assert(ri == 2);
  assert(i == 3);

  foo(++i);
  foo(i++);

  // The prefix operator has the right-to-left associativity, and the
  // example below is equivalent to ++(++i).
  ++++i;

  // The suffix operator has the left-to-right associativity, and the
  // example below is equivalent to (i++)++.  However, for fundamental
  // types, the suffix version is an rvalue and cannot be fed to the
  // suffix version again, because an lvalue is expected.

  // i++++;

  // The suffix version takes precedence over the prefix version, and
  // the example below is equivalent to ++(i++), which fails to
  // compile for the same reason as the example above.

  // ++i++;
  
  // A user-defined (e.g., a string) type can have any semantics for
  // the ++ operator, but we fallow suit.
  string s;

  string &ls = ++s;
  ++ls;
  assert(ls == "**");
  // i++ is an rvalue.  We can initialize an rvalue reference that
  // binds to a temporary object returned by the operator.
  string &&rs = s++;
  assert(rs == "**");
  assert(s == "***");

  // For type A, we go wild with the semantics of incrementation.
  A a("lvalue");
  cout << ++a++ << endl;
  cout << ++++a << endl;
  cout << a++++ << endl;

  cout << ++A("rvalue")++ << endl;
  cout << ++++A("rvalue") << endl;
  cout << A("rvalue")++++ << endl;

  cout << ++std::move(a)++ << endl;
}
