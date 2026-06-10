#ifndef JOBRUNNER_JOB_HPP
#define JOBRUNNER_JOB_HPP

#include <string>
#include <vector>

#include "job_result.hpp"

class job
{
public:
  job() = default;
  auto operator=(job&&) -> job& = delete;
  job(const job&) = default;
  job(job&&) = default;
  auto operator=(const job&) -> job& = delete;
  virtual ~job() = default;
  virtual auto name() const -> std::string = 0;
  virtual auto run() -> job_result = 0;
};

class job_config
{
public:
  ~job_config() = default;

  job_config(std::string name, std::vector<std::string> args);

  job_config(const job_config&) = delete;
  auto operator=(const job_config&) -> job_config& = delete;

  job_config(job_config&&) noexcept = default;
  auto operator=(job_config&&) noexcept -> job_config& = default;

private:
  std::string m_name;
  std::vector<std::string> m_args;
};

#endif  // JOBRUNNER_JOB_HPP
