#include <chrono>
#include <string>
#include <thread>

#include "sleep_job.hpp"

#include "job_result.hpp"

sleep_job::sleep_job(std::chrono::milliseconds duration)
    : m_duration(duration)
{
}

auto sleep_job::name() const -> std::string
{
  return "sleep";
}

auto sleep_job::run() -> job_result
{
  const auto start = std::chrono::steady_clock::now();

  std::this_thread::sleep_for(m_duration);

  const auto end = std::chrono::steady_clock::now();
  const auto elapsed =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  return job_result::ok(name(), elapsed, "slept successfully");
}
