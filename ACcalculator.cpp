#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

using namespace std;

int main() {
    const double pi = acos(-1.0);
    const int columns = 65; // Slightly wider for smoother wave
    const int rows = 21;    // Odd number ensures an exact middle row for 0V

    double Vm, freq, t, phiDegrees;

    cout << "Peak voltage [Vm] in volts: " << flush;
    if (!(cin >> Vm)) {
        cout << "\nPlease enter a valid number.\n";
        return 1;
    }

    cout << "Frequency [f] in hertz: " << flush;
    if (!(cin >> freq) || freq <= 0) {
        cout << "\nPlease enter a valid positive frequency.\n";
        return 1;
    }

    cout << "Time [t] in seconds: " << flush;
    if (!(cin >> t)) {
        cout << "\nPlease enter a valid number.\n";
        return 1;
    }

    cout << "Initial phase [phi] in degrees: " << flush;
    if (!(cin >> phiDegrees)) {
        cout << "\nPlease enter a valid number.\n";
        return 1;
    }

    // Core AC Calculations
    const double phi = phiDegrees * pi / 180.0;
    const double omega = 2.0 * pi * freq;
    const double period = 1.0 / freq;
    const double vRms = fabs(Vm) / sqrt(2.0);
    const double voltageAtTime = Vm * sin(omega * t + phi);

    cout << fixed << setprecision(3);
    cout << "\n--- AC Circuit Results ---\n";
    cout << "Angular frequency (w) : " << omega << " rad/s\n";
    cout << "Time Period (T)       : " << period << " s\n";
    cout << "RMS Voltage (Vrms)    : " << vRms << " V\n";
    cout << "Instantaneous v(" << t << "s): " << voltageAtTime << " V\n\n";

    if (Vm == 0) {
        cout << "Peak voltage is 0V; flat line at 0V.\n";
        return 0;
    }

    // Create a 2D grid initialized with spaces
    vector<vector<char>> grid(rows, vector<char>(columns, ' '));
    int midRow = rows / 2;

    // 1. Draw Axes
    for (int c = 0; c < columns; c++) grid[midRow][c] = '-'; // Time axis (0V)
    for (int r = 0; r < rows; r++) grid[r][0] = '|';         // Voltage axis
    grid[midRow][0] = '+';

    // 2. Plot the continuous Sine Wave (1 full cycle)
    double absVm = fabs(Vm);
    for (int c = 0; c < columns; c++) {
        double angle = (2.0 * pi * c / (columns - 1)) + phi;
        double v = Vm * sin(angle);
        
        // Map voltage [-absVm, +absVm] directly to row [rows-1, 0]
        int r = round(((absVm - v) / (2.0 * absVm)) * (rows - 1));
        if (r >= 0 && r < rows) {
            grid[r][c] = '*';
        }
    }

    // 3. Highlight the user's specific time 't' on the wave with '@'
    double normalizedTime = fmod(t, period);
    if (normalizedTime < 0) normalizedTime += period; // Handle negative t
    int tCol = round((normalizedTime / period) * (columns - 1));
    int tRow = round(((absVm - voltageAtTime) / (2.0 * absVm)) * (rows - 1));
    if (tCol >= 0 && tCol < columns && tRow >= 0 && tRow < rows) {
        grid[tRow][tCol] = '@';
    }

    // 4. Print the Graph with Y-Axis Labels
    cout << "Waveform: One Full Cycle (T = " << period << " s) | '*' = v(t), '@' = Your Point\n\n";
    for (int r = 0; r < rows; r++) {
        if (r == 0)
            cout << setw(8) << absVm << "V ";
        else if (r == midRow)
            cout << setw(8) << 0.0 << "V ";
        else if (r == rows - 1)
            cout << setw(8) << -absVm << "V ";
        else
            cout << "          ";

        for (int c = 0; c < columns; c++) {
            cout << grid[r][c];
        }
        cout << '\n';
    }
    cout << "          0s" << string(columns - 12, ' ') << "T (" << period << "s)\n";

    return 0;
}