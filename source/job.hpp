#ifndef JOB_HEADER_H
#define JOB_HEADER_H

#include "job_result.hpp"
#include <string>
#include <vector>

class Job {
public:
  virtual ~Job() = default;
  virtual std::string name() const = 0;
  virtual JobResult run() = 0;
};

class JobConfig {
public:
  JobConfig(std::string name, std::vector<std::string> args);

  JobConfig(const JobConfig &) = delete;
  JobConfig &operator=(const JobConfig &) = delete;

  JobConfig(JobConfig &&) noexcept = default;
  JobConfig &operator=(JobConfig &&) noexcept = default;

private:
  std::string name_;
  std::vector<std::string> args_;
};

#endif
