#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

#include "shell_job.hpp"

#include <_stdio.h>
#include <sys/wait.h>

#include "job_result.hpp"
#include "temp_file.hpp"

const int buffer_size = 128;

namespace
{
struct command_result
{
  std::string output;
  std::string error;
  int exit_code {};
};
}  // namespace

shell_job::shell_job(std::string command)
    : m_command(std::move(command))
{
}

auto shell_job::name() const -> std::string
{
  return "shell: " + m_command;
}

auto shell_job::run() -> job_result
{
  const auto start = std::chrono::steady_clock::now();
  command_result result;
  std::array<char, buffer_size> buffer {};

  const temp_file tmp_err_file = temp_file();
  const std::string command_with_redirect =
      m_command + " 2> " + tmp_err_file.path().string();

  FILE* pipe =
      popen(command_with_redirect.c_str(), "r");  // NOLINT(cert-env33-c)
  if (pipe == nullptr) {
    return job_result::failed(
        name(), std::chrono::milliseconds(0), "failed to open pipe");
  }

  while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
    result.output += buffer.data();
  }

  int status = pclose(pipe);

  if (WIFEXITED(status)) {
    result.exit_code = WEXITSTATUS(status);
  } else {
    result.exit_code = -1;
  }

  std::ifstream err_stream(tmp_err_file.path());
  if (err_stream.is_open()) {
    std::stringstream err_str;
    err_str << err_stream.rdbuf();
    result.error = err_str.str();
    err_stream.close();
  }

  const auto end = std::chrono::steady_clock::now();
  const auto elapsed =
      std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  if (result.exit_code == 0) {
    return job_result::ok(name(), elapsed, "command succeeded");
  }

  return job_result::failed(
      name(), elapsed, "command failed", result.exit_code);
}
