#include <iostream>
#include <iomanip>

using namespace std;

struct _capacitor
{
    double *time;     // time array
    double *voltage;  // voltage array
    double *current;  // current array
    double C;         // capacitance
};

typedef struct _capacitor Capacitor;

int main()
{
    // Given parameters
    const double dt = 1e-10;
    const double finalTime = 5e-6;
    const int numSteps = static_cast<int>(finalTime / dt);

    const double R = 1000.0;      // 1 kOhm
    const double Cvalue = 100e-12; // 100 pF

    const double Iconst = 1e-2;   // 10 mA
    const double V0 = 10.0;       // 10 V

    // -----------------------------
    // Constant Current Source Case
    // -----------------------------
    Capacitor currentSource;
    currentSource.C = Cvalue;

    currentSource.time = new double[numSteps + 1];
    currentSource.voltage = new double[numSteps + 1];
    currentSource.current = new double[numSteps + 1];

    // Initial conditions
    currentSource.time[0] = 0.0;
    currentSource.voltage[0] = 0.0;
    currentSource.current[0] = Iconst;

    for (int i = 1; i <= numSteps; i++)
    {
        currentSource.time[i] = currentSource.time[i - 1] + dt;

        // Constant current remains unchanged
        currentSource.current[i] = Iconst;

        // Finite difference voltage equation
        currentSource.voltage[i] =
            currentSource.voltage[i - 1] +
            currentSource.current[i - 1] * dt / currentSource.C;
    }

    // -----------------------------
    // Constant Voltage Source Case
    // -----------------------------
    Capacitor voltageSource;
    voltageSource.C = Cvalue;

    voltageSource.time = new double[numSteps + 1];
    voltageSource.voltage = new double[numSteps + 1];
    voltageSource.current = new double[numSteps + 1];

    // Initial conditions
    voltageSource.time[0] = 0.0;
    voltageSource.current[0] = V0 / R; // I(0)=V0/R
    voltageSource.voltage[0] = 0.0;

    for (int i = 1; i <= numSteps; i++)
    {
        voltageSource.time[i] = voltageSource.time[i - 1] + dt;

        // Finite difference current equation
        voltageSource.current[i] =
            voltageSource.current[i - 1] -
            (voltageSource.current[i - 1] /
             (R * voltageSource.C)) * dt;

        // Compute capacitor voltage from current
        voltageSource.voltage[i] =
            voltageSource.voltage[i - 1] +
            voltageSource.current[i - 1] * dt / voltageSource.C;
    }

    // -----------------------------
    // Output Results
    // -----------------------------
    cout << fixed << setprecision(6);

    cout << "\nCONSTANT CURRENT SOURCE\n";
    cout << "Time(s)\t\tVoltage(V)\tCurrent(A)\n";

    for (int i = 0; i <= numSteps; i += 200)
    {
        cout << scientific
             << currentSource.time[i] << "\t"
             << currentSource.voltage[i] << "\t"
             << currentSource.current[i] << endl;
    }

    cout << "\nCONSTANT VOLTAGE SOURCE\n";
    cout << "Time(s)\t\tVoltage(V)\tCurrent(A)\n";

    for (int i = 0; i <= numSteps; i += 200)
    {
        cout << scientific
             << voltageSource.time[i] << "\t"
             << voltageSource.voltage[i] << "\t"
             << voltageSource.current[i] << endl;
    }

    // Free dynamically allocated memory
    delete[] currentSource.time;
    delete[] currentSource.voltage;
    delete[] currentSource.current;

    delete[] voltageSource.time;
    delete[] voltageSource.voltage;
    delete[] voltageSource.current;

    return 0;
}
