#ifndef JOBRUNNER_EXECUTOR_HPP
#define JOBRUNNER_EXECUTOR_HPP

#include "job.hpp"

class executor
{
public:
  executor(const executor&) = default;
  executor(executor&&) = delete;
  auto operator=(const executor&) -> executor& = default;
  auto operator=(executor&&) -> executor& = delete;
  virtual ~executor() = default;
  virtual auto run(std::vector<std::unique_ptr<job>>& jobs)
      -> std::vector<job_result> = 0;
};

class sequential_executor : public executor
{
public:
  sequential_executor(const sequential_executor&) = default;
  sequential_executor(sequential_executor&&) = delete;
  auto operator=(const sequential_executor&) -> sequential_executor& = default;
  auto operator=(sequential_executor&&) -> sequential_executor& = delete;
  auto run(std::vector<std::unique_ptr<job>>& jobs)
      -> std::vector<job_result> override;
};

class parallel_executor : public executor
{
public:
  parallel_executor(const parallel_executor&) = default;
  parallel_executor(parallel_executor&&) = delete;
  auto operator=(const parallel_executor&) -> parallel_executor& = default;
  auto operator=(parallel_executor&&) -> parallel_executor& = delete;
  auto run(std::vector<std::unique_ptr<job>>& jobs)
      -> std::vector<job_result> override;
};

#endif  // JOBRUNNER_EXECUTOR_HPP
