#pragma once
#include <ctime>

// ¼ÆÊ±Æ÷
class TTimer
{
private:
	bool is_start = false;
	clock_t start;
public:
	bool waitFor(clock_t s)
	{
		if (is_start) {
			if ((start + s) <= clock()) {
				is_start = false;
				return true;
			}
			else {
				return false;
			}
		}
		else {
			start = clock();
			is_start = true;
			return false;
		}
	}
};
