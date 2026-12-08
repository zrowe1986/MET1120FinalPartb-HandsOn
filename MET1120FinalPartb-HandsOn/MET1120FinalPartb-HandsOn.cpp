// Weekly Net Earnings Calculator
// MET 1120 - C++ Console Application
// Calculates a worker's weekly pay with overtime at 1.5x for hours over 40.

#include <iostream>
#include <iomanip>
using namespace std;

// Constants
const int    WORK_DAYS = 5;     // working days per week
const double REGULAR_HOURS = 40.0;  // hours paid at regular rate
const double OVERTIME_FACTOR = 1.5;   // time and a half

// Function prototypes
double basePay(double hourlyWage, double totalHours);
double overtimePay(double hourlyWage, double totalHours);

int main()
{
    double hourlyWage = 0.0;   // dollars per hour
    double dailyHours = 0.0;   // hours worked on a single day
    double totalHours = 0.0;   // total hours worked for the week
    double totalPay = 0.0;   // net earnings for the week

    // 1) Get hourly wage
    cout << "Enter the worker's hourly wage ($/hour): ";
    cin >> hourlyWage;
    while (hourlyWage < 0)
    {
        cout << "Wage cannot be negative. Re-enter hourly wage ($/hour): ";
        cin >> hourlyWage;
    }

    // 2) Get hours for each of the five working days using a loop
    // 3) Accumulate total hours
    for (int day = 1; day <= WORK_DAYS; day++)
    {
        cout << "Enter hours worked on day " << day << ": ";
        cin >> dailyHours;
        while (dailyHours < 0 || dailyHours > 24)
        {
            cout << "Hours must be between 0 and 24. Re-enter hours for day " << day << ": ";
            cin >> dailyHours;
        }
        totalHours += dailyHours;
    }

    // 4 & 5) Calculate pay: regular pay plus any overtime
    totalPay = basePay(hourlyWage, totalHours) + overtimePay(hourlyWage, totalHours);

    // Display results with units
    cout << fixed << setprecision(2);
    cout << "\n----- Weekly Earnings Summary -----\n";
    cout << "Hourly wage:             $" << hourlyWage << " per hour\n";
    cout << "Total hours worked:      " << totalHours << " hours\n";
    if (totalHours > REGULAR_HOURS)
    {
        cout << "  Regular hours:         " << REGULAR_HOURS << " hours\n";
        cout << "  Overtime hours:        " << (totalHours - REGULAR_HOURS) << " hours\n";
        cout << "  Regular pay:           $" << basePay(hourlyWage, totalHours) << "\n";
        cout << "  Overtime pay:          $" << overtimePay(hourlyWage, totalHours) << "\n";
    }
    cout << "Total pay:               $" << totalPay << "\n";

    return 0;
}

// Returns pay for hours up to 40 at the regular rate
double basePay(double hourlyWage, double totalHours)
{
    if (totalHours <= REGULAR_HOURS)
        return totalHours * hourlyWage;
    else
        return REGULAR_HOURS * hourlyWage;
}

// Returns pay for hours over 40 at time and a half; 0 if no overtime
double overtimePay(double hourlyWage, double totalHours)
{
    if (totalHours > REGULAR_HOURS)
        return (totalHours - REGULAR_HOURS) * (OVERTIME_FACTOR * hourlyWage);
    else
        return 0.0;
}