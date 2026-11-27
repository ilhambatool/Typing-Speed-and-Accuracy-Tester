// Typing Speed and Accuracy Tester (Version 1)
// C++ handles input, timing and calculations.
// Assembly (analyze.asm) compares the typed text with the original.

#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace std::chrono;

extern "C" int analyzeText(const char* original, const char* typed,
                           int originalLength, int typedLength);

int main() {
    string original = "The quick brown fox jumps over the lazy dog. Typing practice makes every keystroke faster and more accurate.";

    cout << "=== Typing Speed and Accuracy Tester ===" << endl << endl;
    cout << "Type this paragraph exactly, then press Enter:" << endl << endl;
    cout << original << endl << endl;
    cout << "Press Enter to start...";

    string wait;
    getline(cin, wait);

    cout << endl << "GO! Start typing:" << endl;

    // Timer
    auto start = steady_clock::now();
    string typed;
    getline(cin, typed);
    auto end = steady_clock::now();

    double seconds = duration<double>(end - start).count();
    double minutes = seconds / 60;

    // Compare using Assembly
    int originalLength = original.length();
    int typedLength = typed.length();
    int correct = analyzeText(original.c_str(), typed.c_str(), originalLength, typedLength);

    // Total = longer text, so missing and extra characters count as wrong
    int total = originalLength;
    if (typedLength > originalLength) {
        total = typedLength;
    }
    int incorrect = total - correct;

    double accuracy = 0;
    if (total > 0) {
        accuracy = (double)correct / total * 100;
    }

    // Count words: a word starts at a non-space at the beginning or after a space
    int words = 0;
    for (int i = 0; i < typedLength; i++) {
        if (typed[i] != ' ' && (i == 0 || typed[i - 1] == ' ')) {
            words++;
        }
    }

    double wpm = 0;
    if (minutes > 0) {
        wpm = words / minutes;
    }

    cout << fixed << setprecision(2);
    cout << endl << "=== RESULTS ===" << endl;
    cout << "Time taken         : " << seconds << " seconds" << endl;
    cout << "Words typed        : " << words << endl;
    cout << "Typing speed       : " << wpm << " WPM" << endl;
    cout << "Correct characters : " << correct << endl;
    cout << "Wrong characters   : " << incorrect << endl;
    cout << "Accuracy           : " << accuracy << " %" << endl;

    return 0;
}