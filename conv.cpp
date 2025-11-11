#include <string>


int to_int(int* res_ptr, const char* str, int str_len) {
	int status = 0;
	int result = 0;
	int sign = 0;

	for (int i = 0; i < str_len; i++) {
		if (str[i] == '\0') break;

		if (isdigit(str[i])) {
			result = 10 * result + (str[i] - '0');
		}
		else if (sign == 0 && str[i] == '+') {
			sign = 1;
		}
		else if (sign == 0 && str[i] == '-') {
			sign = -1;
		}
		else {
			status = 1;  // error converting
		}
	}

	if (sign != 0) result *= sign;
	*res_ptr = result;
	return status;
}


int to_double(double* res_ptr, const char* str, int str_len) {
	int status = 0;
	int result = 0;
	int sign = 0;
	bool is_dec = false;
	double dec_mul = 0.1;

	for (int i = 0; i < str_len; i++) {
		if (str[i] == '\0') break;

		if (isdigit(str[i])) {
			if (is_dec) {
				result = result + dec_mul * (str[i] - '0');
				dec_mul *= 0.1;
			}
			else {
				result = 10 * result + (str[i] - '0');
			}
		}
		else if (str[i] == '.') {
			is_dec = true;
		}
		else if (sign == 0 && str[i] == '+') {
			sign = 1;
		}
		else if (sign == 0 && str[i] == '-') {
			sign = -1;
		}
		else {
			status = 1;  // error converting
		}
	}

	if (sign != 0) result *= sign;
	*res_ptr = result;
	return status;
}

