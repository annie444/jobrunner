#ifndef JOBRUNNER_RUNNER_HPP
#define JOBRUNNER_RUNNER_HPP

#include <memory>
#include <vector>

#include "job.hpp"
#include "job_result.hpp"

class runner
{
public:
  void add_job(std::unique_ptr<job> job);
  auto run_all() -> std::vector<job_result>;

private:
  std::vector<std::unique_ptr<job>> m_jobs;
};

#endif  // JOBRUNNER_RUNNER_HPP
