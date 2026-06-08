#ifndef EXECUTOR_HEADER_H
#define EXECUTOR_HEADER_H

#include "job.hpp"
#include <functional>
#include <string>

class Executor {
public:
  virtual ~Executor() = default;
  virtual std::vector<JobResult>
  run(std::vector<std::unique_ptr<Job>> &jobs) = 0;
};

class SequentialExecutor : public Executor {};
class ParallelExecutor : public Executor {};

#endif
