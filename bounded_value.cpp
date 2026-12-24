#include "bounded_value.h"

#include <algorithm>
#include <stdexcept>

BoundedValue::BoundedValue(int maximum, int current) : current_(current), maximum_(maximum) {
	if (maximum <= 0 || maximum > kMaxValue || current < 0 || current > maximum) {
		throw std::invalid_argument("Invalid value bounds");
	}
}

int BoundedValue::Current() const { return current_; }

int BoundedValue::Maximum() const { return maximum_; }

bool BoundedValue::IsFull() const { return current_ == maximum_; }

bool BoundedValue::IsEmpty() const { return current_ == 0; }

void BoundedValue::SetCurrent(int current) {
	if (current < 0 || current > maximum_) {
		throw std::invalid_argument("Invalid current value");
	}
	current_ = current;
}

int BoundedValue::Increase(int amount) {
	RequireNonNegative(amount, "The amount of change cannot be negative");
	const int actual_change = std::min(amount, maximum_ - current_);
	current_ += actual_change;
	return actual_change;
}

int BoundedValue::Decrease(int amount) {
	RequireNonNegative(amount, "The amount of change cannot be negative");
	const int actual_change = std::min(amount, current_);
	current_ -= actual_change;
	return actual_change;
}

void BoundedValue::GrowMaximum(int delta) {
	RequireNonNegative(delta, "The maximum cannot be decreased");
	int actual_delta = std::min(delta, kMaxValue - maximum_);
	maximum_ += actual_delta;
	current_ += actual_delta;
}

void BoundedValue::ResetWithMaximum(int new_maximum) {
	if (new_maximum <= 0 || new_maximum > kMaxValue) {
		throw std::invalid_argument("Invalid maximum");
	}
	maximum_ = new_maximum;
	current_ = 0;
}

void BoundedValue::RequireNonNegative(int value, const char* message) const {
	if (value < 0) {
		throw std::invalid_argument(message);
	}
}
