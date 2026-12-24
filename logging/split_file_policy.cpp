#include "split_file_policy.h"

#include <stdexcept>

SplitFilePolicy::SplitFilePolicy(const std::string& info_file_path,
	const std::string& error_file_path)
	: info_file_(info_file_path, std::ios::app),
	error_file_(error_file_path, std::ios::app) {
	if (!info_file_.is_open()) {
		throw std::runtime_error("Cannot open info log file: " + info_file_path);
	}
	if (!error_file_.is_open()) {
		throw std::runtime_error("Cannot open error log file: " + error_file_path);
	}
}

void SplitFilePolicy::Write(LogLevel level, const std::string& message) {
	if (level == LogLevel::kAppError || level == LogLevel::kGameError) {
		error_file_ << message << '\n';
		error_file_.flush();
	} else {
		info_file_ << message << '\n';
		info_file_.flush();
	}
}
