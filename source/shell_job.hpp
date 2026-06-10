#ifndef JOBRUNNER_SHELL_JOB_HPP
#define JOBRUNNER_SHELL_JOB_HPP

#include "job.hpp"

class shell_job final : public job
{
public:
  explicit shell_job(std::string command);

  auto name() const -> std::string override;
  auto run() -> job_result override;

private:
  std::string m_command;
};

#endif  // SHELL_JOB_HEADER_H
