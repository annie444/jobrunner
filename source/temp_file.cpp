#include <cstdlib>
#include <filesystem>
#include <random>
#include <string>

#include "temp_file.hpp"

using std::string;

namespace fs = std::filesystem;

constexpr std::size_t temp_name_length = 16;

namespace
{
auto generate_safe_name(std::mt19937& generator) -> std::string
{
  const std::string safe_chars = "0123456789"
                                      "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                      "abcdefghijklmnopqrstuvwxyz"
                                      "-_";

  std::uniform_int_distribution<std::size_t> distribution(
      0, safe_chars.size() - 1);

  std::string result;
  result.reserve(temp_name_length);
  for (std::size_t i = 0; i < temp_name_length; ++i) {
    result += safe_chars[distribution(generator)];
  }
  return result;
}

auto generate_unique_temp_file(const fs::path& base_dir) -> fs::path
{
  std::random_device rand;
  std::mt19937 generator(rand());

  fs::path unique_path;
  bool unique_found = false;
  while (!unique_found) {
    std::string unique_name = generate_safe_name(generator);
    unique_path = base_dir / (unique_name + ".tmp");
    if (!fs::exists(unique_path)) {
      unique_found = true;
    }
  }
  return unique_path;
}

auto ensure_directory_exists(const fs::path& dir) -> void
{
  if (!fs::exists(dir)) {
    fs::create_directories(dir);
  }
}
}  // namespace

temp_file::temp_file()
{
  fs::path temp_dir = fs::temp_directory_path();
  ensure_directory_exists(temp_dir);
  m_path = generate_unique_temp_file(temp_dir);
}

temp_file::temp_file(const fs::path& path)
{
  ensure_directory_exists(path);
  m_path = generate_unique_temp_file(path);
}

temp_file::temp_file(const fs::path& path, const string& suffix)
{
  ensure_directory_exists(path);
  m_path = generate_unique_temp_file(path);
  m_path += suffix;
}

temp_file::~temp_file()
{
  if (fs::exists(m_path)) {
    fs::remove(m_path);
  }
}

auto temp_file::path() const -> fs::path
{
  return m_path;
}
