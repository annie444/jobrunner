#ifndef JOB_RESULT_HEADER_H
#define JOB_RESULT_HEADER_H

#include <string>
#include <variant>

template <typename T, typename E> class Result {
public:
  static Result ok(T value);
  static Result err(E error);

  bool is_ok() const;
  T &value();
  E &error();

private:
  std::variant<T, E> data_;
};

class JobError {
public:
  std::string render() const;
};

template <typename T> class Metric : Result<T, JobError> {
public:
  Metric(std::string name, T value);
  std::string render() const;
};

class JobResult : Metric<std::string> {};

#endif
