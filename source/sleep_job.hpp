#ifndef JOBRUNNER_SLEEP_JOB_HPP
#define JOBRUNNER_SLEEP_JOB_HPP

#include <chrono>
#include <string>

#include "job.hpp"

class sleep_job final : public job
{
public:
  explicit sleep_job(std::chrono::milliseconds duration);
  auto name() const -> std::string override;
  auto run() -> job_result override;

private:
  std::chrono::milliseconds m_duration;
};

#endif  // JOBRUNNER_SLEEP_JOB_HPP
