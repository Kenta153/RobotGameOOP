#ifndef ROBOT_GAME_LOGGING_SPLIT_FILE_POLICY_H_
#define ROBOT_GAME_LOGGING_SPLIT_FILE_POLICY_H_

#include <fstream>
#include <string>

#include "log_level.h"

class SplitFilePolicy {
public:
	SplitFilePolicy(const std::string& info_file_path,
		const std::string& error_file_path);

	void Write(LogLevel level, const std::string& message);

private:
	std::ofstream info_file_;
	std::ofstream error_file_;
};

#endif  // ROBOT_GAME_LOGGING_SPLIT_FILE_POLICY_H_
