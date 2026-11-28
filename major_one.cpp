#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

const double BASE_FEE = 18.50;
const double TIER1_RATE = 0.08;
const double TIER2_RATE = 0.12;
const double TIER3_RATE = 0.16;
const double TIER1_LIMIT = 500.0;
const double TIER2_LIMIT = 1000.0;
const double TAX_RATE = 0.055;

double roundMoney(double value)
{
    return static_cast<long long>(value * 100.0 + 0.5) / 100.0;
}

double readNumber(string prompt)
{
    string line;
    string extra;
    double value;
    while (true)
    {
        cout << prompt;
        getline(cin, line);
        stringstream ss(line);
        if (ss >> value && !(ss >> extra))
        {
            return value;
        }
        cout << "Invalid input. Please enter a numeric value." << endl;
    }
}

string readText(string prompt)
{
    string line;
    while (true)
    {
        cout << prompt;
        getline(cin, line);
        if (line.find_first_not_of(" \t") != string::npos)
        {
            return line;
        }
        cout << "Input cannot be empty. Please try again." << endl;
    }
}

void printLine(string label, double amount)
{
    cout << left << setw(38) << label << "$" << right << setw(11) << amount << endl;
}

int main()
{
    cout << fixed << setprecision(2);

    cout << "======================================================" << endl;
    cout << "                 Orange Walk BEL Agency         " << endl;
    cout << "               MONTHLY BILLING CALCULATOR             " << endl;
    cout << "======================================================" << endl;
    cout << endl;

    string account = readText("Enter Customer Account Number : ");
    string name = readText("Enter Customer Full Name       : ");

    double previous = readNumber("Enter Previous Reading (kWh)  : ");
    while (previous < 0)
    {
        cout << "Error: Reading cannot be negative." << endl;
        previous = readNumber("Enter Previous Reading (kWh)  : ");
    }

    double current = readNumber("Enter Current Reading (kWh)   : ");
    while (current < 0 || current < previous)
    {
        if (current < 0)
        {
            cout << "Error: Reading cannot be negative." << endl;
        }
        else
        {
            cout << "Error: Current reading cannot be less than previous reading." << endl;
        }
        current = readNumber("Enter Current Reading (kWh)   : ");
    }

    cout << endl;
    cout << "Computing charges... Done." << endl;
    cout << endl;

    double units = current - previous;

    double tier1Units = 0.0;
    double tier2Units = 0.0;
    double tier3Units = 0.0;

    if (units <= TIER1_LIMIT)
    {
        tier1Units = units;
    }
    else if (units <= TIER2_LIMIT)
    {
        tier1Units = TIER1_LIMIT;
        tier2Units = units - TIER1_LIMIT;
    }
    else
    {
        tier1Units = TIER1_LIMIT;
        tier2Units = TIER2_LIMIT - TIER1_LIMIT;
        tier3Units = units - TIER2_LIMIT;
    }

    double tier1Cost = roundMoney(tier1Units * TIER1_RATE);
    double tier2Cost = roundMoney(tier2Units * TIER2_RATE);
    double tier3Cost = roundMoney(tier3Units * TIER3_RATE);
    double subtotal = tier1Cost + tier2Cost + tier3Cost;
    double tax = roundMoney(subtotal * TAX_RATE);
    double total = BASE_FEE + subtotal + tax;

    cout << "======================================================" << endl;
    cout << "               ITEMIZED UTILITY INVOICE               " << endl;
    cout << "======================================================" << endl;
    cout << "Account Number       : " << account << endl;
    cout << "Customer Name        : " << name << endl;
    cout << "Total Consumption    : " << units << " kWh" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "Line Item Breakdown                     Amount ($)    " << endl;
    cout << "------------------------------------------------------" << endl;

    printLine("Base Customer Charge", BASE_FEE);

    stringstream t1;
    t1 << fixed << setprecision(2) << "Tier 1 Usage (First " << tier1Units << " kWh)";
    printLine(t1.str(), tier1Cost);

    stringstream t2;
    t2 << fixed << setprecision(2) << "Tier 2 Usage (Next  " << tier2Units << " kWh)";
    printLine(t2.str(), tier2Cost);

    stringstream t3;
    t3 << fixed << setprecision(2) << "Tier 3 Usage (Excess " << tier3Units << " kWh)";
    printLine(t3.str(), tier3Cost);

    cout << "------------------------------------------------------" << endl;
    printLine("Total Consumption Subtotal", subtotal);
    printLine("Municipal Clean Energy Surcharge (5.5%)", tax);
    cout << "======================================================" << endl;
    printLine("TOTAL BALANCE DUE", total);
    cout << "======================================================" << endl;
    cout << "Payment Due Date: 21 Days From Statement Generation." << endl;
    cout << "Thank you for being a valued customer!" << endl;

    return 0;
}