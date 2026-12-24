#include "file_level_generator.h"

#include <fstream>
#include <stdexcept>

FileLevelGenerator::FileLevelGenerator(const std::vector<std::string>& level_files)
	: level_files_(level_files) {
	if (level_files_.empty()) {
		throw std::invalid_argument("Level file list cannot be empty");
	}
}

void FileLevelGenerator::Reset() { current_index_ = 0; }

bool FileLevelGenerator::HasNextLevel() const {
	return current_index_ < static_cast<int>(level_files_.size());
}

int FileLevelGenerator::CurrentLevelNumber() const { return current_index_; }

void FileLevelGenerator::SetCurrentLevelNumber(int level_number) {
	if (level_number < 1 || level_number > static_cast<int>(level_files_.size())) {
		throw std::out_of_range("Saved level number is out of range");
	}
	current_index_ = level_number;
}

Level* FileLevelGenerator::CreateNextLevel(const GameModifiers& modifiers, Robot& player) {
	if (!HasNextLevel()) {
		throw std::logic_error("No more levels available");
	}
	const std::vector<std::string> layout = ReadLayoutFromFile(level_files_[current_index_]);
	const int enemy_rank = 1 + modifiers.EnemyRankBonus();
	Level* level = factory_.CreateFromLayout(layout, player, enemy_rank, 0);
	++current_index_;
	return level;
}

std::vector<std::string> FileLevelGenerator::ReadLayoutFromFile(const std::string& path) const {
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("Cannot open level file: " + path);
	}
	std::vector<std::string> layout;
	std::string line;
	while (std::getline(file, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (!line.empty()) {
			layout.push_back(line);
		}
	}
	if (layout.empty()) {
		throw std::runtime_error("Level file is empty: " + path);
	}
	return layout;
}
