#include <iostream>
#include "AnyType.h"

int main() {
  AnyType a = 100;
  AnyType b = std::string("Hello");

  std::cout << "Initial state:" << std::endl;
  std::cout << "a = " << a << ", type: " << a.Type() << std::endl;
  std::cout << "b = " << b << ", type: " << b.Type() << std::endl;

  std::cout << "\nSwap" << std::endl;
  Swap(a, b); 
  std::cout << "a = " << a << ", type: " << a.Type() << std::endl;
  std::cout << "b = " << b << ", type: " << b.Type() << std::endl;

  std::cout << "\nReset" << std::endl;
  std::cout << "b currently has value: " << std::boolalpha << b.HasValue() << std::endl;
  b.Reset();
  std::cout << "After b.reset(), b = " << b << std::endl;
  std::cout << "b now has value: " << std::boolalpha << b.HasValue() << std::endl;

  std::cout << "\ntype-safe get" << std::endl;
  try {
    std::cout << "Trying to get string from a..." << std::endl;
    std::string& s = a.Get<std::string>();
    s.append(" World!");
    std::cout << "Success! a is now: " << a << std::endl;

    std::cout << "\nTrying to get int from a..." << std::endl;
    int i = a.Get<int>();
    std::cout << "This will not be printed." << std::endl;

  }
  catch (const std::bad_any_cast& e) {
    std::cerr << "Caught expected exception: " << e.what() << std::endl;
  }

  return 0;
}