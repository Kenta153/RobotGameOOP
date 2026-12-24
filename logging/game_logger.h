#ifndef ROBOT_GAME_LOGGING_GAME_LOGGER_H_
#define ROBOT_GAME_LOGGING_GAME_LOGGER_H_

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

#include "log_config.h"
#include "logger.h"

template <typename OutputPolicy>
class GameLogger : public Logger {
public:
	GameLogger(OutputPolicy& policy, const LogConfig& config)
		: policy_(policy), config_(config) {}

	void Log(LogLevel level, const std::string& message) override {
		const char* tag = "";
		switch (level) {
			case LogLevel::kAppInfo:
				if (!config_.app_info) return;
				tag = "APP_INFO";
				break;
			case LogLevel::kGameInfo:
				if (!config_.game_info) return;
				tag = "GAME_INFO";
				break;
			case LogLevel::kAppError:
				if (!config_.app_error) return;
				tag = "APP_ERROR";
				break;
			case LogLevel::kGameError:
				if (!config_.game_error) return;
				tag = "GAME_ERROR";
				break;
		}
		const std::time_t now = std::time(nullptr);
		std::ostringstream out;
		out << '[' << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S") << "] ["
			<< tag << "] " << message;
		policy_.Write(level, out.str());
	}

private:
	OutputPolicy& policy_;
	LogConfig config_;
};

#endif
