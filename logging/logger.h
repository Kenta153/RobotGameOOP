#ifndef ROBOT_GAME_LOGGER_H_
#define ROBOT_GAME_LOGGER_H_

#include <string>
#include "log_level.h"

class Logger {
public:
	virtual ~Logger() = default;
	virtual void Log(LogLevel level, const std::string& message) = 0;

	void LogAppInfo(const std::string& message) { Log(LogLevel::kAppInfo, message); }
	void LogGameInfo(const std::string& message) { Log(LogLevel::kGameInfo, message); }
	void LogAppError(const std::string& message) { Log(LogLevel::kAppError, message); }
	void LogGameError(const std::string& message) { Log(LogLevel::kGameError, message); }
};

#endif
