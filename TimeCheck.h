#pragma once
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

// Function to convert formatted time string to std::chrono::time_point

struct CheckTime {

    int Check() {
        // Two formatted time strings
        std::string startTimeString = "10:30:00";
        std::string endTimeString = "14:45:30";

        // Convert strings to time points
        auto startTimePoint = stringToTimePoint(startTimeString);
        auto endTimePoint = stringToTimePoint(endTimeString);

        // Calculate the duration between two time points
        auto duration = endTimePoint - startTimePoint;

        // Convert duration to hours, minutes, and seconds
        auto hours = std::chrono::duration_cast<std::chrono::hours>(duration).count();
        duration -= std::chrono::hours(hours);
        auto minutes = std::chrono::duration_cast<std::chrono::minutes>(duration).count();
        duration -= std::chrono::minutes(minutes);
        auto seconds = std::chrono::duration_cast<std::chrono::seconds>(duration).count();

        // Output the time difference
        std::cout << "Time difference: " << hours << " hours, " << minutes << " minutes, " << seconds << " seconds."
            << std::endl;

        return 0;
    }

private:
    static std::chrono::system_clock::time_point stringToTimePoint(const std::string& timeString) {
        std::tm tm = {};
        std::istringstream ss(timeString);
        ss >> std::get_time(&tm, "%H:%M:%S");

        if (ss.fail()) {
            throw std::invalid_argument("Invalid time format");
        }

        auto timeSinceEpoch = std::chrono::system_clock::from_time_t(std::mktime(&tm));
        return timeSinceEpoch;
    }
};