#include <iostream>
#include "BestPractices.h"
#include <vector>

#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <chrono>

// Function to convert time string to minutes since epoch
std::size_t timeStringToMinutes(const std::string& timeString) {
    std::tm tmStruct = {};
    std::istringstream timeStream(timeString);

    // Specify the format of the time string
    timeStream >> std::get_time(&tmStruct, "%Y-%m-%d %H:%M:%S");

    if (timeStream.fail()) {
        std::cerr << "Failed to parse time string." << std::endl;
        return 0;
    }

    // Convert the std::tm structure to a time_point
    std::chrono::system_clock::time_point timePoint = std::chrono::system_clock::from_time_t(std::mktime(&tmStruct));

    // Calculate the duration in minutes
    auto duration = std::chrono::duration_cast<std::chrono::minutes>(timePoint.time_since_epoch());

    return static_cast<std::size_t>(duration.count());
}

int main() {
    std::string startTimeString = "2024-01-31 07:30:00";
    std::string endTimeString = "2024-01-31 06:22:00";

    std::size_t startMinutes = timeStringToMinutes(startTimeString);
    std::size_t endMinutes = timeStringToMinutes(endTimeString);

    std::size_t timeDifference = startMinutes - endMinutes;

    // Output the result
    std::cout << "Time difference in minutes: " << timeDifference << " minutes." << std::endl;


	//std::unique_ptr<int> g = std::make_unique<int>(4);
	//auto y = X(std::move(g));

	return 0;
}