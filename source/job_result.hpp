#ifndef JOBRUNNER_JOB_RESULT_HPP
#define JOBRUNNER_JOB_RESULT_HPP

#include <chrono>
#include <optional>
#include <string>

struct job_result
{
  std::string job_name;
  bool success;
  std::optional<int> exit_code;
  std::chrono::milliseconds duration;
  std::string message;

  static auto ok(std::string name,
                 std::chrono::milliseconds duration,
                 std::string message = {}) -> job_result
  {
    return {
        .job_name = std::move(name),
        .success = true,
        .exit_code = 0,
        .duration = duration,
        .message = std::move(message),

    };
  }

  static auto failed(std::string name,
                     std::chrono::milliseconds duration,
                     std::string message,
                     std::optional<int> exit_code = std::nullopt) -> job_result
  {
    return {
        .job_name = std::move(name),
        .success = false,
        .exit_code = exit_code,
        .duration = duration,
        .message = std::move(message),
    };
  }
};

#endif  // JOBRUNNER_JOB_RESULT_HPP
