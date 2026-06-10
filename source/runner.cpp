#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

#include "runner.hpp"

#include "job.hpp"
#include "job_result.hpp"

void runner::add_job(std::unique_ptr<job> job)
{
  if (!job) {
    throw std::invalid_argument("cannot add null job");
  }
  m_jobs.push_back(std::move(job));
}

auto runner::run_all() -> std::vector<job_result>
{
  std::vector<job_result> results;

  results.reserve(m_jobs.size());

  for (auto& job : m_jobs) {
    results.push_back(job->run());
  }

  return results;
}
