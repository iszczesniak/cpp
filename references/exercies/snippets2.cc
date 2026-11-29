#include <cassert>
#include <iostream>

using namespace std;

void foo(int &)
{
  cout << __PRETTY_FUNCTION__ << endl;
}

void foo(int &&)
{
  cout << __PRETTY_FUNCTION__ << endl;
}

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

}
