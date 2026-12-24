#include "single_file_policy.h"

#include <stdexcept>

SingleFilePolicy::SingleFilePolicy(const std::string& file_path)
	: file_(file_path, std::ios::app) {
	if (!file_.is_open()) {
		throw std::runtime_error("Cannot open log file: " + file_path);
	}
}

void SingleFilePolicy::Write(LogLevel, const std::string& message) {
	file_ << message << '\n';
	file_.flush();
}
