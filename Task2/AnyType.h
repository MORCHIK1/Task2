#pragma once

#include <iostream>
#include <string>
#include <any>     
#include <utility> 
#include <typeinfo>


class AnyType {
public:
  AnyType() = default;

  template <typename T>
  AnyType(T&& value) : m_Data(std::forward<T>(value)) {}

  AnyType(const AnyType& other) = default;

  AnyType(AnyType&& other) noexcept = default;

  template<typename T>
  AnyType& operator=(T&& value) {
    m_Data = std::forward<T>(value);
    return *this;
  }

  AnyType& operator=(const AnyType& other) = default;

  AnyType& operator=(AnyType&& other) noexcept = default;

  void Reset() noexcept {
    m_Data.reset();
  }

  void Swap(AnyType& other) noexcept {
    m_Data.swap(other.m_Data);
  }

  const std::type_info& TypeInfo() const noexcept {
    return m_Data.type();
  }

  const char* Type() const noexcept {
    return HasValue() ? m_Data.type().name() : typeid(void).name();
  }

  bool HasValue() const noexcept {
    return m_Data.has_value();
  }

  template<typename T>
  T& Get() {
    return std::any_cast<T&>(m_Data);
  }

  template<typename T>
  const T& Get() const {
    return std::any_cast<const T&>(m_Data);
  }

  friend std::ostream& operator<<(std::ostream& os, const AnyType& var);

private:
  std::any m_Data;
};

void Swap(AnyType& lhs, AnyType& rhs) noexcept {
  lhs.Swap(rhs);
}

std::ostream& operator<<(std::ostream& os, const AnyType& var) {
  if (!var.HasValue()) {
    os << "[empty]";
    return os;
  }

  const auto& type = var.TypeInfo();
  if (type == typeid(int)) {
    os << var.Get<int>();
  }
  else if (type == typeid(double)) {
    os << var.Get<double>();
  }
  else if (type == typeid(const char*)) {
    os << var.Get<const char*>();
  }
  else if (type == typeid(std::string)) {
    os << var.Get<std::string>();
  }
  else {
    os << "[unprintable type: " << var.Type() << "]";
  }
  return os;
}