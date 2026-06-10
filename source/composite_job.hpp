#ifndef JOBRUNNER_COMPOSITE_JOB_HPP
#define JOBRUNNER_COMPOSITE_JOB_HPP

#include "job.hpp"

class composite_job : public job
{
public:
  composite_job(const composite_job&) = delete;
  composite_job(composite_job&&) = delete;
  auto operator=(const composite_job&) -> composite_job& = delete;
  auto operator=(composite_job&&) -> composite_job& = delete;
};

#endif  // JOBRUNNER_COMPOSITE_JOB_HPP
