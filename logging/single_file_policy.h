#ifndef ROBOT_GAME_LOGGING_SINGLE_FILE_POLICY_H_
#define ROBOT_GAME_LOGGING_SINGLE_FILE_POLICY_H_

#include <fstream>
#include <string>

#include "log_level.h"

class SingleFilePolicy {
public:
	explicit SingleFilePolicy(const std::string& file_path);

	void Write(LogLevel level, const std::string& message);

private:
	std::ofstream file_;
};

#endif  // ROBOT_GAME_LOGGING_SINGLE_FILE_POLICY_H_
