#include "logger.h"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace sis {

namespace {
std::string timestamp() {
    std::time_t now = std::time(nullptr);
    std::tm tm{};
    localtime_r(&now, &tm);
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}
}  // namespace

void log(Level level, const std::string& message) {
    const char* env = std::getenv("SIS_LOG_FILE");
    std::string path = env ? env : "/var/log/sis.log";
    std::ofstream out(path, std::ios::app);
    if (out) {
        out << timestamp() << " [" << (level == Level::Info ? "INFO" : "ERROR") << "] "
            << message << "\n";
    }
}

}  // namespace sis
