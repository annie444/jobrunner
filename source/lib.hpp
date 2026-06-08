#ifndef JOBRUNNER_LIB_HPP
#define JOBRUNNER_LIB_HPP

#include <string>
#include <string_view>

/**
 * @brief The core implementation of the executable
 *
 * This class makes up the library part of the executable, which means that the
 * main logic is implemented here. This kind of separation makes it easy to
 * test the implementation for the executable, because the logic is nicely
 * separated from the command-line logic implemented in the main function.
 */
struct library
{
  const static constexpr std::string_view license_info =
      "jobrunner, Copyright (C) 2026 Analetta \"Annie\" Ehler\n\n\
jobrunner comes with ABSOLUTELY NO WARRANTY. This is free\
software, and you are welcome to redistribute it under\
certain conditions.\n";

  /**
   * @brief Simply initializes the name member to the name of the project
   */
  library();

  std::string name;
};

#endif  // JOBRUNNER_LIB_HPP
