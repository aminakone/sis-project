#pragma once
#include <string>

namespace sis {

enum class Level { Info, Error };

// Appends one line to the log file (env SIS_LOG_FILE, default /var/log/sis.log).
void log(Level level, const std::string& message);

}  // namespace sis
