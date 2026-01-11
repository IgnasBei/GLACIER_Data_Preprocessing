#ifndef DISPLAY_H
#define DISPLAY_H

#include <string>
#include <vector>

class Display {
public:
    static void init();
    static void showReading(float concentration, bool alert);
    static void showAlert(const std::string& message);
    static void showStatus(const std::string& status);
};

#endif
