#ifndef JOBRUNNER_RESULT_HPP
#define JOBRUNNER_RESULT_HPP

#include <variant>

template<typename T, typename E>
class result
{
public:
  result(const result&) = delete;
  result(result&&) = delete;
  auto operator=(const result&) -> result& = delete;
  auto operator=(result&&) -> result& = delete;
  ~result() = default;

  explicit result(T value);
  explicit result(E error);

  static auto ok(T value) -> result;
  static auto err(E error) -> result;

  auto is_ok() const -> bool;
  auto value() -> T&;
  auto error() -> E&;

private:
  std::variant<T, E> m_data;
};

#endif  // JOBRUNNER_RESULT_HPP
