#ifndef ROBOT_GAME_BOUNDED_VALUE_H_
#define ROBOT_GAME_BOUNDED_VALUE_H_

class BoundedValue {
public:
	static constexpr int kMaxValue = 1000000;

	BoundedValue(int maximum, int current);

	int Current() const;
	int Maximum() const;
	bool IsFull() const;
	bool IsEmpty() const;

	void SetCurrent(int current);
	int Increase(int amount);
	int Decrease(int amount);

	void GrowMaximum(int delta);
	void ResetWithMaximum(int new_maximum);

private:
	void RequireNonNegative(int value, const char* message) const;

	int current_;
	int maximum_;
};

#endif  // ROBOT_GAME_BOUNDED_VALUE_H_
