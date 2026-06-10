#ifndef JOBRUNNER_TEMP_FILE_HPP
#define JOBRUNNER_TEMP_FILE_HPP

#include <filesystem>

class temp_file
{
public:
  temp_file();
  explicit temp_file(const std::filesystem::path& path);
  temp_file(const std::filesystem::path& path, const std::string& suffix);
  ~temp_file();
  temp_file(const temp_file&) = default;
  temp_file(temp_file&&) = delete;
  auto operator=(const temp_file&) -> temp_file& = default;
  auto operator=(temp_file&&) -> temp_file& = delete;

  auto path() const -> std::filesystem::path;

private:
  std::filesystem::path m_path;
};

#endif  // JOBRUNNER_TEMP_FILE_HPP
