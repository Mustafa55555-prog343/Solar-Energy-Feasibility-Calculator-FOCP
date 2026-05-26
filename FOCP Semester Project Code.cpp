#define _USE_MATH_DEFINES  // This must come before including <cmath>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <limits>
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;

namespace Color {
    const string RESET = "\033[0m";
    const string RED = "\033[31m";
    const string GREEN = "\033[32m";
    const string YELLOW = "\033[33m";
    const string BLUE = "\033[34m";
    const string MAGENTA = "\033[35m";
    const string CYAN = "\033[36m";
    const string BOLD = "\033[1m";
}

// Constants for calculations
const double WAPDA_TARIFF = 55.63;      // February 2024 base tariff
const double PEAK_TARIFF = 78.83;       // Peak rate for time-of-use
const double OFF_PEAK_TARIFF = 31.13;   // Off-peak rate
const double CO2_PER_KWH = 0.9;     // kg of CO2 per kWh
const double NET_METERING_RATE = 8.5;   // Updated net metering rate
const int AVERAGE_SUNLIGHT_HOURS = 6.5; // Updated average for Pakistan
const double MONO_PANEL_COST = 32000.0;  // 300W Tier-1 panel
const double POLY_PANEL_COST = 26000.0;  // 300W panel
const double LITHIUM_BATTERY_COST = 95000.0; // 200Ah Lithium
const double LEAD_ACID_BATTERY_COST = 35000.0; // 200Ah Lead-Acid
const double GRID_TIE_INVERTER_COST = 75000.0; // 5kW grid-tie
const double HYBRID_INVERTER_COST = 95000.0;   // 5kW hybrid
const double GENERATOR_FUEL_COST = 323.38; // Latest petrol price
const double DIESEL_FUEL_COST = 287.33;   // Latest diesel price
const double GENERATOR_FUEL_PER_KWH = 0.4; // Liters per kWh
const double UPS_BATTERY_LIFE = 3.0;       // Years
const double UPS_EFFICIENCY = 0.85;        // 85% efficiency
const double FUEL_SURCHARGE = 4.92;     // Latest FPA
const double TV_FEE = 35.0;              // Fixed TV fee
const double ELECTRICITY_DUTY = 0.015;    // 1.5% duty
const double GST = 0.18;                // 18% GST
const double PTV_FEE = 35.0;             // Fixed PTV fee
const double PEAK_HOURS = 3.0;           // Average peak hours per day
const double QUARTERLY_TAX = 0.075;      // 7.5% tax

// If M_PI is still not defined, add this definition:
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Structure to store appliance information
struct Appliance {
    string name;
    double power;      // Watts
    double avgUsage;   // Hours per day
    int quantity;
};

// Structure to store solar system components
struct SolarSystem {
    int numPanels;
    int numBatteries;
    string inverterType;
    double totalCost;
    double dailyGeneration;
};

// Structure to store location data
struct LocationData {
    string city;
    double sunlightHours;
    double averageTemperature;
    bool hasNetMetering;
    double loadSheddingHours;
};

// Structure to store alternative energy options
struct AlternativeEnergy {
    double generatorInitialCost;
    double generatorMonthlyCost;
    double upsCost;
    double upsMonthlyBill;
    double gridOnlyCost;
};

// Add these new structures after the existing ones
struct SolarPanel {
    string brand;
    string type;
    int wattage;
    double efficiency;
    double cost;
    int warrantyYears;
};

struct Inverter {
    string brand;
    string type;
    int capacity;
    double efficiency;
    double cost;
    int warrantyYears;
};

struct Battery {
    string brand;
    string type;
    int capacity;
    int voltage;
    double cost;
    int warrantyYears;
    int cycleLife;
};

class UIHelper {
public:
    static void printHeader(const string& text) {
        int width = 65;
        string border(width, '=');
        cout << "\n" << Color::CYAN << border << Color::RESET << "\n";
        cout << Color::BOLD << centerText(text, width) << Color::RESET << "\n";
        cout << Color::CYAN << border << Color::RESET << "\n\n";
    }

    static void printSubHeader(const string& text) {
        cout << Color::YELLOW << "\n" << text << "\n";
        cout << string(text.length(), '-') << Color::RESET << "\n";
    }

    static string centerText(const string& text, int width) {
        int padding = (width - text.length()) / 2;
        return string(padding, ' ') + text;
    }

    static void displayProgressBar(const string& task, int total = 20) {
        cout << task;
        cout.flush();
        for (int i = 0; i < total; ++i) {
            cout << Color::GREEN << "▓" << Color::RESET;
            cout.flush();
            this_thread::sleep_for(chrono::milliseconds(100));
        }
        cout << " Done!" << endl;
    }
};

// Class to handle all solar calculations
class SolarCalculator {
private:
    vector<Appliance> appliances;
    map<string, pair<double, double>> applianceDatabase;
    SolarSystem recommendedSystem;
    double totalDailyConsumption;

    vector<SolarPanel> availablePanels;
    vector<Inverter> availableInverters;
    vector<Battery> availableBatteries;

    SolarPanel selectedPanel;
    Inverter selectedInverter;
    Battery selectedBattery;

    void initializeApplianceDatabase() {
        // Format: {name, {power in watts, average usage hours}}
        applianceDatabase = {
            {"1.5 Ton AC", {1750, 5}},
            {"2 Ton AC", {2200, 5}},
            {"Television", {100, 5}},
            {"Refrigerator", {200, 16}},
            {"Washing Machine", {800, 1.5}},
            {"LED Bulb", {10, 10}},
            {"Microwave", {1200, 0.75}},
            {"Dishwasher", {1400, 1.5}},
            {"Ceiling Fan", {60, 8}},
            {"Toaster", {1000, 0.25}},
            {"Iron", {1000, 0.5}}
        };
    }

    void initializeEquipmentDatabase() {
        // Solar Panels (keeping previous prices)
        availablePanels = {
            {"Longi", "Monocrystalline", 550, 21.5, 48600, 25},
            {"JinkoSolar", "Monocrystalline", 475, 21.0, 42120, 25},
            {"Canadian Solar", "Monocrystalline", 460, 20.8, 39960, 25},
            {"Trina Solar", "Monocrystalline", 425, 20.5, 37800, 25},
            {"Risen", "Monocrystalline", 410, 20.0, 35640, 25},
            {"JA Solar", "Polycrystalline", 340, 17.5, 29160, 25},
            {"Suntech", "Polycrystalline", 335, 17.2, 28080, 25}
        };

        // Inverters (25% increase)
        availableInverters = {
            {"Solis", "Grid-Tie", 5000, 97.8, 131250, 7},     // 105000 * 1.25
            {"Growatt", "Hybrid", 5000, 98.0, 135000, 7},     // 108000 * 1.25
            {"INVT", "Grid-Tie", 5000, 97.5, 115000, 5},      // 92000 * 1.25
            {"Must Solar", "Hybrid", 5000, 97.0, 118750, 5},   // 95000 * 1.25
            {"Voltronic", "Hybrid", 5000, 97.2, 122500, 5},   // 98000 * 1.25
            {"SolarMax", "Grid-Tie", 5000, 97.0, 112500, 5}   // 90000 * 1.25
        };

        // Batteries (keeping previous prices)
        availableBatteries = {
            {"Pylontech", "Lithium-Ion", 200, 48, 192400, 10, 6000},
            {"JNTECH", "Lithium-Ion", 200, 48, 182000, 8, 5000},
            {"EVE", "Lithium-Ion", 200, 48, 171600, 8, 5000},
            {"Narada", "Lead-Acid", 200, 12, 46800, 5, 2000},
            {"Exide", "Lead-Acid", 200, 12, 44720, 5, 1800},
            {"Phoenix", "Lead-Acid", 200, 12, 41600, 5, 1800}
        };
    }

    void displayFormattedCost(const string& label, double cost) {
        cout << setw(30) << left << label
            << Color::GREEN << "PKR " << fixed << setprecision(2)
            << cost << Color::RESET << endl;
    }

public:
    SolarCalculator() {
        initializeApplianceDatabase();
        totalDailyConsumption = 0;
        initializeEquipmentDatabase();
    }

    void displayWelcomeMessage() {
        UIHelper::printHeader("Welcome to Solar Energy Feasibility Calculator");

        cout << Color::CYAN << "This program will help you evaluate the feasibility of switching to\n"
            << "solar energy for your home or business in Pakistan.\n\n" << Color::RESET;

        UIHelper::printSubHeader("How Solar Power Works in Pakistan:");
        cout << Color::BOLD;
        cout << "1. Solar panels convert sunlight into DC electricity\n";
        cout << "2. Inverters convert DC to AC power for home use\n";
        cout << "3. Excess power can be stored in batteries or sold back to the grid\n";
        cout << "4. Net metering allows you to sell excess power to the grid\n" << Color::RESET;

        cout << "\nPress Enter to continue...";
        cin.get();
    }

    void inputApplianceData() {
        cout << "\nAvailable Appliances:\n";
        cout << "----------------------------------------\n";
        int index = 1;
        for (const auto& app : applianceDatabase) {
            cout << index++ << ". " << app.first << " ("
                << app.second.first << "W, avg. "
                << app.second.second << " hrs/day)\n";
        }

        char addMore;
        do {
            cout << "\nEnter appliance number to add: ";
            int choice;
            cin >> choice;

            if (choice < 1 || choice > applianceDatabase.size()) {
                cout << "Invalid choice. Please try again.\n";
                continue;
            }

            auto it = applianceDatabase.begin();
            advance(it, choice - 1);

            cout << "Enter quantity: ";
            int qty;
            cin >> qty;

            Appliance app;
            app.name = it->first;
            app.power = it->second.first;
            app.avgUsage = it->second.second;
            app.quantity = qty;
            appliances.push_back(app);

            cout << "Add another appliance? (y/n): ";
            cin >> addMore;
        } while (addMore == 'y' || addMore == 'Y');
    }

    void calculateConsumption() {
        totalDailyConsumption = 0;

        cout << "\nDaily Energy Consumption Breakdown:\n";
        cout << "----------------------------------------\n";
        cout << setw(20) << "Appliance" << setw(10) << "Qty"
            << setw(15) << "Power (W)" << setw(15) << "Hours"
            << setw(20) << "Daily kWh\n";
        cout << "----------------------------------------\n";

        for (const auto& app : appliances) {
            double dailyKWh = (app.power * app.quantity * app.avgUsage) / 1000.0;
            totalDailyConsumption += dailyKWh;

            cout << setw(20) << app.name
                << setw(10) << app.quantity
                << setw(15) << app.power
                << setw(15) << app.avgUsage
                << setw(20) << fixed << setprecision(2) << dailyKWh << endl;
        }

        cout << "----------------------------------------\n";
        cout << "Total Daily Consumption: " << totalDailyConsumption << " kWh\n";
    }

    void calculateSolarSystemRequirements() {
        // Calculate required system size with 20% buffer
        double requiredDailyGeneration = totalDailyConsumption * 1.2;

        // Calculate number of panels needed
        // Assuming 300W panels operating at 80% efficiency for 6 hours
        double dailyGenerationPerPanel = 0.3 * 0.8 * AVERAGE_SUNLIGHT_HOURS;
        recommendedSystem.numPanels = ceil(requiredDailyGeneration / dailyGenerationPerPanel);

        // Calculate battery requirements (2 days backup)
        double batteryCapacityNeeded = totalDailyConsumption * 2 * 1000; // Convert to Wh
        recommendedSystem.numBatteries = ceil(batteryCapacityNeeded / (200 * 12)); // 200Ah, 12V batteries

        // Select inverter type based on system size
        recommendedSystem.inverterType = (totalDailyConsumption > 10) ? "MPPT" : "PWM";

        // Calculate daily generation
        recommendedSystem.dailyGeneration = recommendedSystem.numPanels * dailyGenerationPerPanel;

        displaySystemRequirements();
    }

    void displaySystemRequirements() {
        cout << "\nRecommended Solar System Configuration:\n";
        cout << "========================================\n";
        cout << "Number of 300W Solar Panels: " << recommendedSystem.numPanels << endl;
        cout << "Number of 200Ah Batteries: " << recommendedSystem.numBatteries << endl;
        cout << "Recommended Inverter Type: " << recommendedSystem.inverterType << endl;
        cout << "Estimated Daily Generation: " << fixed << setprecision(2)
            << recommendedSystem.dailyGeneration << " kWh\n";
    }

    void calculateCosts() {
        // Component costs
        double panelCost = recommendedSystem.numPanels * 25000.0; // 300W Mono panels
        double batteryCost = recommendedSystem.numBatteries * 25000.0; // 200Ah batteries
        double inverterCost = (recommendedSystem.inverterType == "MPPT") ? 45000.0 : 30000.0;
        double installationCost = 20000.0;

        recommendedSystem.totalCost = panelCost + batteryCost + inverterCost + installationCost;

        cout << "\nSystem Cost Breakdown:\n";
        cout << "=====================\n";
        cout << "Solar Panels: PKR " << fixed << setprecision(0) << panelCost << endl;
        cout << "Batteries: PKR " << batteryCost << endl;
        cout << "Inverter: PKR " << inverterCost << endl;
        cout << "Installation: PKR " << installationCost << endl;
        cout << "----------------------------------------\n";
        cout << "Total System Cost: PKR " << recommendedSystem.totalCost << endl;
    }

    void calculateROI() {
        // Monthly grid electricity cost
        double monthlyGridCost = totalDailyConsumption * 30 * WAPDA_TARIFF;

        // Monthly savings (accounting for maintenance)
        double monthlySavings = monthlyGridCost - 2000; // 2000 PKR monthly maintenance

        // Calculate payback period
        double paybackPeriod = recommendedSystem.totalCost / (monthlySavings * 12);

        // Calculate 10-year savings
        double tenYearSavings = (monthlySavings * 12 * 10) - recommendedSystem.totalCost;

        cout << "\nFinancial Analysis:\n";
        cout << "==================\n";
        cout << "Monthly Grid Electricity Cost: PKR " << fixed << setprecision(0)
            << monthlyGridCost << endl;
        cout << "Monthly Savings with Solar: PKR " << monthlySavings << endl;
        cout << "Payback Period: " << fixed << setprecision(1) << paybackPeriod
            << " years\n";
        cout << "10-Year Savings: PKR " << fixed << setprecision(0)
            << tenYearSavings << endl;
    }

    void calculateEnvironmentalImpact() {
        // Calculate annual CO2 reduction
        double annualCO2Reduction = totalDailyConsumption * 365 * CO2_PER_KWH;

        // Calculate equivalent trees (1 tree absorbs 22 kg CO2 per year)
        int equivalentTrees = ceil(annualCO2Reduction / 22.0);

        cout << "\nEnvironmental Impact:\n";
        cout << "===================\n";
        cout << "Annual CO2 Reduction: " << fixed << setprecision(0)
            << annualCO2Reduction << " kg\n";
        cout << "Equivalent to Planting: " << equivalentTrees << " trees\n";
    }

    void displayNetMeteringBenefits() {
        // Assume 20% excess generation during peak hours
        double dailyExcessGeneration = recommendedSystem.dailyGeneration * 0.2;
        double monthlyNetMeteringIncome = dailyExcessGeneration * 30 * NET_METERING_RATE;

        cout << "\nNet Metering Benefits:\n";
        cout << "====================\n";
        cout << "Estimated Daily Excess Generation: " << fixed << setprecision(2)
            << dailyExcessGeneration << " kWh\n";
        cout << "Potential Monthly Income from Net Metering: PKR "
            << monthlyNetMeteringIncome << endl;
    }

    void displayDetailedSolarInfo() {
        cout << "\n=================================================================\n";
        cout << "                  Solar Power in Pakistan - Overview               \n";
        cout << "=================================================================\n\n";

        cout << "Net Metering in Pakistan:\n";
        cout << "-------------------------\n";
        cout << "- Introduced by NEPRA in 2015\n";
        cout << "- Allows selling excess power back to the grid\n";
        cout << "- Available through K-Electric, IESCO, LESCO, MEPCO, and other DISCOs\n";
        cout << "- Billing is done on a monthly net basis\n\n";

        cout << "Solar Panel Types:\n";
        cout << "----------------\n";
        cout << "1. Monocrystalline Panels:\n";
        cout << "   - Higher efficiency (20-22%)\n";
        cout << "   - Better performance in low light\n";
        cout << "   - Cost: PKR " << MONO_PANEL_COST << " per 300W panel\n\n";

        cout << "2. Polycrystalline Panels:\n";
        cout << "   - Lower cost option\n";
        cout << "   - Efficiency around 15-17%\n";
        cout << "   - Cost: PKR " << POLY_PANEL_COST << " per 300W panel\n\n";

        cout << "Battery Options:\n";
        cout << "--------------\n";
        cout << "1. Lithium-ion Batteries:\n";
        cout << "   - Longer lifespan (10-15 years)\n";
        cout << "   - Higher efficiency (95%)\n";
        cout << "   - Cost: PKR " << LITHIUM_BATTERY_COST << " per 200Ah\n\n";

        cout << "2. Lead-Acid Batteries:\n";
        cout << "   - More affordable option\n";
        cout << "   - Lifespan 5-8 years\n";
        cout << "   - Cost: PKR " << LEAD_ACID_BATTERY_COST << " per 200Ah\n\n";

        cout << "Press Enter to continue...";
        cin.get();
    }

    void getLocationData() {
        LocationData location;
        cout << "\nEnter your city (Karachi/Lahore/Islamabad/Other): ";
        cin >> location.city;
        cin.ignore();

        if (location.city == "Karachi") {
            location.sunlightHours = 7.5;
            location.averageTemperature = 32;
            location.hasNetMetering = true;
            location.loadSheddingHours = 1;
        }
        else if (location.city == "Lahore") {
            location.sunlightHours = 6.8;
            location.averageTemperature = 30;
            location.hasNetMetering = true;
            location.loadSheddingHours = 2;
        }
        else if (location.city == "Islamabad") {
            location.sunlightHours = 6.5;
            location.averageTemperature = 28;
            location.hasNetMetering = true;
            location.loadSheddingHours = 1.5;
        }
        else {
            cout << "Enter average daily sunlight hours: ";
            cin >> location.sunlightHours;
            cout << "Enter average temperature (°C): ";
            cin >> location.averageTemperature;
            cout << "Is net metering available? (1/0): ";
            cin >> location.hasNetMetering;
            cout << "Average daily loadshedding hours: ";
            cin >> location.loadSheddingHours;
        }

        displayLocationAnalysis(location);
    }

    void displayLocationAnalysis(const LocationData& location) {
        cout << "\nLocation Analysis for " << location.city << ":\n";
        cout << "====================================\n";
        cout << "Average Daily Sunlight: " << location.sunlightHours << " hours\n";
        cout << "Average Temperature: " << location.averageTemperature << "°C\n";
        cout << "Net Metering Available: " << (location.hasNetMetering ? "Yes" : "No") << "\n";
        cout << "Average Loadshedding: " << location.loadSheddingHours << " hours/day\n\n";

        // Temperature efficiency impact
        double tempEfficiencyLoss = max(0.0, (location.averageTemperature - 25) * 0.005);
        cout << "Temperature Impact on System:\n";
        cout << "- Panel efficiency loss due to temperature: "
            << fixed << setprecision(1) << (tempEfficiencyLoss * 100) << "%\n";
    }

    void displayFinancingOptions() {
        cout << "\nFinancing Options Available in Pakistan (2024):\n";
        cout << "=========================================\n";

        cout << "1. State Bank of Pakistan's Renewable Energy Scheme:\n";
        cout << "   - Up to 100% financing\n";
        cout << "   - Maximum financing: PKR 150 million\n";
        cout << "   - Interest rate: 8.2% p.a.\n";
        cout << "   - Repayment period: up to 10 years\n";
        cout << "   - Grace period: Up to 6 months\n\n";

        cout << "2. Commercial Bank Options:\n";
        cout << "   a) Meezan Bank Islamic Solar Finance\n";
        cout << "      - Profit rate: 13-15% p.a.\n";
        cout << "      - Financing up to 80%\n";
        cout << "   b) HBL Green Energy Finance\n";
        cout << "      - Interest rate: 12-14% p.a.\n";
        cout << "      - Tenure: up to 7 years\n";
        cout << "   c) Bank Alfalah Solar Finance\n";
        cout << "      - Interest rate: 13-15% p.a.\n";
        cout << "      - Quick approval process\n\n";

        cout << "3. Solar Company Payment Plans:\n";
        cout << "   - Down payment: 35-45%\n";
        cout << "   - Monthly installments: 12-36 months\n";
        cout << "   - Processing fee: 2-3%\n";
        cout << "   - Documentation charges: PKR 5,000-10,000\n";
        cout << "   - Early settlement option available\n";
    }

    void displayDetailedPanelInfo() {
        cout << "\nDetailed Solar Panel Information for Pakistani Market:\n";
        cout << "================================================\n\n";

        cout << "1. Tier-1 Monocrystalline Panels:\n";
        cout << "   Brands: Longi, JinkoSolar, Canadian Solar\n";
        cout << "   - 450W Panel: PKR 42,000 - 45,000\n";
        cout << "   - 540W Panel: PKR 52,000 - 55,000\n";
        cout << "   - Efficiency: 20-22%\n";
        cout << "   - Best for: Limited roof space, premium installations\n\n";

        cout << "2. Standard Monocrystalline Panels:\n";
        cout << "   Brands: Risen, JA Solar, Trina\n";
        cout << "   - 400W Panel: PKR 35,000 - 38,000\n";
        cout << "   - 450W Panel: PKR 40,000 - 42,000\n";
        cout << "   - Efficiency: 19-20%\n";
        cout << "   - Best for: Most residential installations\n\n";

        cout << "3. Polycrystalline Panels:\n";
        cout << "   Various Brands\n";
        cout << "   - 330W Panel: PKR 28,000 - 30,000\n";
        cout << "   - 400W Panel: PKR 32,000 - 35,000\n";
        cout << "   - Efficiency: 15-17%\n";
        cout << "   - Best for: Budget installations\n\n";

        cout << "Press Enter to continue...";
        cin.get();
    }

    void compareWithAlternatives() {
        AlternativeEnergy alt;

        // Calculate generator costs
        alt.generatorInitialCost = (totalDailyConsumption < 10) ? 85000.0 : 150000.0; // 5kVA or 10kVA
        double monthlyFuelCost = totalDailyConsumption * 30 * GENERATOR_FUEL_PER_KWH * GENERATOR_FUEL_COST;
        alt.generatorMonthlyCost = monthlyFuelCost + 3000.0; // Including maintenance

        // Calculate UPS costs
        alt.upsCost = (totalDailyConsumption < 5) ? 45000.0 : 75000.0; // Basic or Premium UPS
        alt.upsMonthlyBill = (totalDailyConsumption / UPS_EFFICIENCY) * 30 * WAPDA_TARIFF;

        // Calculate grid-only costs
        alt.gridOnlyCost = totalDailyConsumption * 30 * WAPDA_TARIFF;

        displayAlternativeComparison(alt);
    }

    void displayAlternativeComparison(const AlternativeEnergy& alt) {
        cout << "\nComparison with Alternative Power Sources:\n";
        cout << "=======================================\n\n";

        cout << "1. Grid Electricity Only:\n";
        cout << "   Monthly Cost: PKR " << fixed << setprecision(0) << alt.gridOnlyCost << "\n";
        cout << "   Advantages:\n";
        cout << "   - No initial investment\n";
        cout << "   - No maintenance required\n";
        cout << "   Disadvantages:\n";
        cout << "   - Subject to load shedding\n";
        cout << "   - Rising electricity costs\n";
        cout << "   - Environmental impact\n\n";

        cout << "2. Generator Backup:\n";
        cout << "   Initial Cost: PKR " << alt.generatorInitialCost << "\n";
        cout << "   Monthly Running Cost: PKR " << alt.generatorMonthlyCost << "\n";
        cout << "   Advantages:\n";
        cout << "   - Reliable backup power\n";
        cout << "   - Quick startup\n";
        cout << "   Disadvantages:\n";
        cout << "   - High fuel costs\n";
        cout << "   - Regular maintenance\n";
        cout << "   - Noise and pollution\n\n";

        cout << "3. UPS System:\n";
        cout << "   Initial Cost: PKR " << alt.upsCost << "\n";
        cout << "   Monthly Grid Bill: PKR " << alt.upsMonthlyBill << "\n";
        cout << "   Advantages:\n";
        cout << "   - Low maintenance\n";
        cout << "   - No fuel costs\n";
        cout << "   Disadvantages:\n";
        cout << "   - Limited backup time\n";
        cout << "   - Battery replacement every " << UPS_BATTERY_LIFE << " years\n";
        cout << "   - Not suitable for heavy loads\n\n";

        cout << "4. Solar Power System:\n";
        cout << "   Initial Cost: PKR " << recommendedSystem.totalCost << "\n";
        cout << "   Monthly Maintenance: PKR 2,000\n";
        cout << "   Advantages:\n";
        cout << "   - Long-term cost savings\n";
        cout << "   - Environmental benefits\n";
        cout << "   - Government incentives\n";
        cout << "   - Net metering benefits\n";
        cout << "   Disadvantages:\n";
        cout << "   - Higher initial investment\n";
        cout << "   - Weather dependent\n\n";

        // Calculate and display 10-year cost comparison
        double solarTenYearCost = recommendedSystem.totalCost + (2000 * 12 * 10);
        double gridTenYearCost = alt.gridOnlyCost * 12 * 10;
        double generatorTenYearCost = alt.generatorInitialCost + (alt.generatorMonthlyCost * 12 * 10);
        double upsTenYearCost = alt.upsCost + (alt.upsMonthlyBill * 12 * 10) +
            ((alt.upsCost * 0.4) * (10 / UPS_BATTERY_LIFE)); // Battery replacements

        cout << "10-Year Cost Comparison:\n";
        cout << "----------------------\n";
        cout << "Solar System:    PKR " << solarTenYearCost << endl;
        cout << "Grid Only:       PKR " << gridTenYearCost << endl;
        cout << "Generator:       PKR " << generatorTenYearCost << endl;
        cout << "UPS System:      PKR " << upsTenYearCost << endl;

        // Recommendation
        cout << "\nRecommendation:\n";
        cout << "--------------\n";
        vector<pair<string, double>> options = {
            {"Solar System", solarTenYearCost},
            {"Grid Only", gridTenYearCost},
            {"Generator", generatorTenYearCost},
            {"UPS System", upsTenYearCost}
        };

        auto minCost = min_element(options.begin(), options.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });

        cout << "Based on 10-year cost analysis, " << minCost->first
            << " appears to be the most economical choice.\n";
    }

    void generateFullReport() {
        calculateConsumption();
        calculateSolarSystemRequirements();
        calculateCosts();
        calculateROI();
        displayDetailedFinancialAnalysis();
        displayFeasibilityAnalysis();
        calculateEnvironmentalImpact();
        displayNetMeteringBenefits();
        compareWithAlternatives();
    }

    void displayProgressBar(const string& task, int delay_ms = 500) {
        cout << task;
        cout.flush();
        for (int i = 0; i < 3; i++) {
            cout << ".";
            cout.flush();
            this_thread::sleep_for(chrono::milliseconds(delay_ms));
        }
        cout << "Done!" << endl;
    }

    void displaySolarBasics() {
        cout << "\n=================================================================\n";
        cout << "                     How Solar Power Works                         \n";
        cout << "=================================================================\n\n";

        cout << "Step 1: Solar Panel Operation\n";
        cout << "-------------------------\n";
        cout << "- Photovoltaic cells convert sunlight into DC electricity\n";
        cout << "- Each cell produces about 0.5V\n";
        cout << "- Cells are connected in series to form panels\n";
        cout << "- A typical 300W panel has 60-72 cells\n\n";

        cout << "Step 2: Power Conversion\n";
        cout << "--------------------\n";
        cout << "- Inverter converts DC to AC power\n";
        cout << "- Power is synchronized with grid frequency (50Hz in Pakistan)\n";
        cout << "- MPPT technology maximizes power output\n\n";

        cout << "Step 3: Energy Storage\n";
        cout << "------------------\n";
        cout << "- Excess power charges batteries\n";
        cout << "- Stored energy used during night/cloudy days\n";
        cout << "- Modern systems use smart charge controllers\n\n";

        cout << "Press Enter to continue...";
        cin.get();
    }

    void displayNetMeteringGuide() {
        cout << "\nNet Metering Guide for Pakistan:\n";
        cout << "==============================\n\n";

        cout << "Registration Process:\n";
        cout << "1. Submit application to DISCO (K-Electric, LESCO, etc.)\n";
        cout << "2. Technical feasibility study\n";
        cout << "3. Installation of bi-directional meter\n";
        cout << "4. Testing and commissioning\n\n";

        cout << "Benefits:\n";
        cout << "- Excess units credited to next bill\n";
        cout << "- Credits valid for 3 years\n";
        cout << "- Reduced payback period\n";
        cout << "- Support green energy initiative\n\n";

        cout << "Requirements:\n";
        cout << "- 3-phase connection\n";
        cout << "- Maximum capacity: 1MW\n";
        cout << "- Grid-tie inverter compliance\n";
        cout << "- Safety equipment installation\n\n";
    }

    void displaySeasonalAnalysis() {
        cout << "\nSeasonal Performance Analysis:\n";
        cout << "===========================\n\n";

        cout << "Summer (April-September):\n";
        cout << "- Peak generation period\n";
        cout << "- Higher temperature reduces efficiency\n";
        cout << "- Longer daylight hours (12-14 hours)\n";
        cout << "- Best time for net metering benefits\n\n";

        cout << "Winter (October-March):\n";
        cout << "- Lower generation due to shorter days\n";
        cout << "- Better efficiency in cool weather\n";
        cout << "- More cleaning required (fog/dust)\n";
        cout << "- Average 6-8 hours of useful sunlight\n\n";
    }

    void displayMaintenanceSchedule() {
        cout << "\nRecommended Maintenance Schedule:\n";
        cout << "==============================\n\n";

        cout << "Monthly Tasks:\n";
        cout << "- Visual inspection of panels\n";
        cout << "- Check inverter display/readings\n";
        cout << "- Monitor battery water levels\n\n";

        cout << "Quarterly Tasks:\n";
        cout << "- Clean solar panels\n";
        cout << "- Check all electrical connections\n";
        cout << "- Verify mounting structure integrity\n\n";

        cout << "Annual Tasks:\n";
        cout << "- Professional system inspection\n";
        cout << "- Calibration check of inverters\n";
        cout << "- Complete battery maintenance\n";
        cout << "- Update monitoring software\n\n";
    }

    void displayDetailedFinancialAnalysis() {
        cout << "\n=================================================================\n";
        cout << "                    Detailed Financial Analysis                    \n";
        cout << "=================================================================\n\n";

        // Calculate monthly grid electricity costs with all charges
        double baseGridCost = totalDailyConsumption * 30 * WAPDA_TARIFF;
        double peakUsageCost = (totalDailyConsumption * PEAK_HOURS / 24) * 30 * (PEAK_TARIFF - WAPDA_TARIFF);
        double fuelSurcharge = totalDailyConsumption * 30 * FUEL_SURCHARGE;
        double electricityDuty = baseGridCost * ELECTRICITY_DUTY;
        double gstAmount = (baseGridCost + peakUsageCost + fuelSurcharge) * GST;
        double quarterlyTaxAmount = baseGridCost * QUARTERLY_TAX;

        cout << "Current Grid Electricity Bill Breakdown:\n";
        cout << "-----------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "Base Electricity Cost:     PKR " << baseGridCost << endl;
        cout << "Peak Hour Charges:         PKR " << peakUsageCost << endl;
        cout << "Fuel Price Adjustment:     PKR " << fuelSurcharge << endl;
        cout << "Electricity Duty:          PKR " << electricityDuty << endl;
        cout << "GST (17%):                PKR " << gstAmount << endl;
        cout << "TV Fee:                    PKR " << TV_FEE << endl;
        cout << "Quarterly Tax:             PKR " << quarterlyTaxAmount << endl;
        cout << "----------------------------------------\n";
        double totalGridBill = baseGridCost + peakUsageCost + fuelSurcharge +
            electricityDuty + gstAmount + TV_FEE + quarterlyTaxAmount;
        cout << "Total Monthly Grid Bill:   PKR " << totalGridBill << "\n\n";

        // Calculate solar costs
        double solarMonthlyMaintenance = 2000.0;
        double solarMonthlyLoanPayment = 0.0;
        if (recommendedSystem.totalCost > 0) {
            // Assuming 6% interest rate over 5 years
            double monthlyInterestRate = 0.06 / 12;
            int numberOfPayments = 60;
            solarMonthlyLoanPayment = (recommendedSystem.totalCost * monthlyInterestRate) /
                (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
        }

        cout << "Solar Power Monthly Costs:\n";
        cout << "-----------------------\n";
        cout << "Monthly Maintenance:        PKR " << solarMonthlyMaintenance << endl;
        cout << "Monthly Loan Payment:       PKR " << solarMonthlyLoanPayment << endl;
        cout << "----------------------------------------\n";
        double totalSolarMonthlyCost = solarMonthlyMaintenance + solarMonthlyLoanPayment;
        cout << "Total Monthly Solar Cost:   PKR " << totalSolarMonthlyCost << "\n\n";

        // Calculate generator costs
        double generatorFuelCost = totalDailyConsumption * GENERATOR_FUEL_PER_KWH *
            GENERATOR_FUEL_COST * 30;
        double generatorMaintenance = 3000.0;
        cout << "Generator Monthly Costs:\n";
        cout << "----------------------\n";
        cout << "Fuel Cost:                 PKR " << generatorFuelCost << endl;
        cout << "Maintenance:               PKR " << generatorMaintenance << endl;
        cout << "----------------------------------------\n";
        double totalGeneratorCost = generatorFuelCost + generatorMaintenance;
        cout << "Total Monthly Generator:    PKR " << totalGeneratorCost << "\n\n";

        // Monthly savings comparison
        cout << "Monthly Savings Analysis:\n";
        cout << "----------------------\n";
        cout << "Savings vs Grid:           PKR " << (totalGridBill - totalSolarMonthlyCost) << endl;
        cout << "Savings vs Generator:      PKR " << (totalGeneratorCost - totalSolarMonthlyCost) << "\n\n";

        // Yearly projection
        cout << "Yearly Financial Projection:\n";
        cout << "-------------------------\n";
        double yearlyGridCost = totalGridBill * 12;
        double yearlySolarCost = totalSolarMonthlyCost * 12;
        double yearlyGeneratorCost = totalGeneratorCost * 12;

        cout << "Annual Grid Cost:          PKR " << yearlyGridCost << endl;
        cout << "Annual Solar Cost:         PKR " << yearlySolarCost << endl;
        cout << "Annual Generator Cost:     PKR " << yearlyGeneratorCost << endl;
        cout << "Annual Savings with Solar: PKR " << (yearlyGridCost - yearlySolarCost) << "\n\n";

        // Long-term analysis
        cout << "Long-term Financial Analysis (25 years):\n";
        cout << "---------------------------------\n";
        double solarLifetimeCost = recommendedSystem.totalCost + (solarMonthlyMaintenance * 12 * 25);
        double gridLifetimeCost = yearlyGridCost * 25;
        double generatorLifetimeCost = yearlyGeneratorCost * 25;

        cout << "25-Year Grid Cost:         PKR " << gridLifetimeCost << endl;
        cout << "25-Year Solar Cost:        PKR " << solarLifetimeCost << endl;
        cout << "25-Year Generator Cost:    PKR " << generatorLifetimeCost << endl;
        cout << "Lifetime Savings:          PKR " << (gridLifetimeCost - solarLifetimeCost) << "\n\n";

        // ROI Analysis
        double monthlyNetSavings = totalGridBill - totalSolarMonthlyCost;
        double paybackPeriodYears = recommendedSystem.totalCost / (monthlyNetSavings * 12);
        double roi = ((gridLifetimeCost - solarLifetimeCost) / solarLifetimeCost) * 100;

        cout << "Return on Investment Analysis:\n";
        cout << "---------------------------\n";
        cout << "Payback Period:            " << fixed << setprecision(1)
            << paybackPeriodYears << " years\n";
        cout << "25-Year ROI:               " << roi << "%\n";
        cout << "Monthly Net Savings:       PKR " << monthlyNetSavings << "\n\n";

        // Recommendation
        cout << "Financial Recommendation:\n";
        cout << "----------------------\n";
        if (roi > 100) {
            cout << "HIGHLY RECOMMENDED: Solar installation offers excellent financial returns.\n";
        }
        else if (roi > 50) {
            cout << "RECOMMENDED: Solar installation offers good financial returns.\n";
        }
        else {
            cout << "EVALUATE: Consider factors beyond financial returns.\n";
        }
    }

    void displayFeasibilityAnalysis() {
        cout << "\n=================================================================\n";
        cout << "                    Solar Feasibility Analysis                     \n";
        cout << "=================================================================\n\n";

        // Calculate key metrics
        double monthlyGridBill = totalDailyConsumption * 30 * WAPDA_TARIFF;
        double annualSavings = (monthlyGridBill - 2000) * 12;  // Subtract monthly maintenance
        double paybackPeriod = recommendedSystem.totalCost / annualSavings;
        double roi = ((annualSavings * 25) - recommendedSystem.totalCost) / recommendedSystem.totalCost * 100;

        cout << "Key Decision Factors:\n";
        cout << "-------------------\n";

        // Roof Space Analysis
        double requiredRoofSpace = recommendedSystem.numPanels * 2; // 2 sq meters per panel
        cout << "1. Space Requirements:\n";
        cout << "   - Required roof space: " << requiredRoofSpace << " square meters\n";
        cout << "   - Minimum recommended space: " << requiredRoofSpace * 1.2 << " square meters (with spacing)\n\n";

        // Financial Viability
        cout << "2. Financial Viability:\n";
        cout << "   - Initial Investment: PKR " << fixed << setprecision(0) << recommendedSystem.totalCost << "\n";
        cout << "   - Monthly Savings: PKR " << (monthlyGridBill - 2000) << "\n";
        cout << "   - Payback Period: " << fixed << setprecision(1) << paybackPeriod << " years\n";
        cout << "   - 25-Year ROI: " << roi << "%\n\n";

        // Usage Pattern Analysis
        cout << "3. Usage Pattern Analysis:\n";
        cout << "   - Daily Consumption: " << totalDailyConsumption << " kWh\n";
        cout << "   - System Generation: " << recommendedSystem.dailyGeneration << " kWh\n";
        double selfConsumptionRate = min(totalDailyConsumption / recommendedSystem.dailyGeneration * 100, 100.0);
        cout << "   - Self-Consumption Rate: " << fixed << setprecision(1) << selfConsumptionRate << "%\n\n";

        // Risk Assessment
        cout << "4. Risk Assessment:\n";
        cout << "   - Equipment Warranty Coverage: 25 years for panels\n";
        cout << "   - Performance Degradation: 0.5-0.7% per year\n";
        cout << "   - Maintenance Requirements: Quarterly cleaning, annual inspection\n\n";

        // Overall Recommendation
        cout << "Overall Feasibility Assessment:\n";
        cout << "----------------------------\n";
        int feasibilityScore = 0;

        // Financial Score (0-40 points)
        if (paybackPeriod < 4) feasibilityScore += 40;
        else if (paybackPeriod < 6) feasibilityScore += 30;
        else if (paybackPeriod < 8) feasibilityScore += 20;
        else feasibilityScore += 10;

        // Usage Score (0-30 points)
        if (selfConsumptionRate > 90) feasibilityScore += 30;
        else if (selfConsumptionRate > 70) feasibilityScore += 20;
        else feasibilityScore += 10;

        // ROI Score (0-30 points)
        if (roi > 200) feasibilityScore += 30;
        else if (roi > 150) feasibilityScore += 20;
        else feasibilityScore += 10;

        cout << "Feasibility Score: " << feasibilityScore << "/100\n\n";

        cout << "Final Recommendation:\n";
        if (feasibilityScore >= 80) {
            cout << "HIGHLY RECOMMENDED ★★★★★\n";
            cout << "- Excellent financial returns\n";
            cout << "- Optimal usage pattern\n";
            cout << "- Strong long-term benefits\n";
        }
        else if (feasibilityScore >= 60) {
            cout << "RECOMMENDED ★★★★\n";
            cout << "- Good financial returns\n";
            cout << "- Suitable usage pattern\n";
            cout << "- Positive long-term outlook\n";
        }
        else if (feasibilityScore >= 40) {
            cout << "CONSIDER WITH CAUTION ★★★\n";
            cout << "- Moderate financial returns\n";
            cout << "- Some optimization needed\n";
            cout << "- Evaluate alternatives\n";
        }
        else {
            cout << "NOT RECOMMENDED AT THIS TIME ★★\n";
            cout << "- Limited financial benefits\n";
            cout << "- Consider energy efficiency improvements first\n";
            cout << "- Re-evaluate after consumption patterns change\n";
        }

        // Additional Considerations
        cout << "\nAdditional Considerations:\n";
        cout << "------------------------\n";
        cout << "1. Property Value Impact:\n";
        cout << "   - Estimated property value increase: 3-4%\n";
        cout << "   - Enhanced marketability\n";
        cout << "   - Green building certification potential\n\n";

        cout << "2. Environmental Impact:\n";
        cout << "   - Annual CO2 reduction: " << fixed << setprecision(0)
            << (totalDailyConsumption * 365 * CO2_PER_KWH) << " kg\n";
        cout << "   - Equivalent to planting "
            << (totalDailyConsumption * 365 * CO2_PER_KWH / 22) << " trees\n";
        cout << "   - Reduced carbon footprint\n\n";

        cout << "3. Future Considerations:\n";
        cout << "   - Expected electricity tariff increases\n";
        cout << "   - Potential additional government incentives\n";
        cout << "   - Technology improvements and upgrade options\n\n";

        // Energy Efficiency Recommendations
        cout << "Energy Efficiency Recommendations:\n";
        cout << "--------------------------------\n";
        if (totalDailyConsumption > 20) {
            cout << "High Consumption Detected - Consider these improvements:\n";
            cout << "1. LED lighting upgrade\n";
            cout << "2. Energy-efficient appliances\n";
            cout << "3. Improved insulation\n";
            cout << "4. Smart energy monitoring\n";
        }
        else {
            cout << "Moderate Consumption - Optional improvements:\n";
            cout << "1. Regular maintenance of appliances\n";
            cout << "2. Smart power strips\n";
            cout << "3. Natural ventilation optimization\n";
        }
    }

    void displayTariffTrends() {
        cout << "\nElectricity Tariff Trends in Pakistan:\n";
        cout << "===================================\n\n";

        cout << "Historical Tariff Increases:\n";
        cout << "2021: PKR 24.82 per unit\n";
        cout << "2022: PKR 31.50 per unit\n";
        cout << "2023: PKR 48.84 per unit\n";
        cout << "2024: PKR 55.63 per unit (current)\n";
        cout << "2025: PKR 62.30 per unit (projected)\n\n";

        cout << "Recent Price Components (February 2024):\n";
        cout << "- Base Tariff: PKR 55.63\n";
        cout << "- Fuel Price Adjustment: PKR 4.92\n";
        cout << "- GST: 18%\n";
        cout << "- Electricity Duty: 1.5%\n";
        cout << "- Quarterly Adjustment: 7.5%\n\n";

        // Calculate future projections with current inflation
        double inflationRate = 0.15; // 15% annual inflation
        double projectedTariff = WAPDA_TARIFF;

        cout << "Projected Tariff Increases (Based on 15% Annual Inflation):\n";
        for (int year = 1; year <= 5; year++) {
            projectedTariff *= (1 + inflationRate);
            cout << "202" << 4 + year << ": PKR " << fixed << setprecision(2)
                << projectedTariff << " per unit\n";
        }
    }

    void displayQualityGuidelines() {
        cout << "\nSolar Equipment Quality Guidelines:\n";
        cout << "==============================\n\n";

        cout << "Panel Quality Tiers:\n";
        cout << "1. Tier-1 Manufacturers (Recommended)\n";
        cout << "   - Bloomberg listed companies\n";
        cout << "   - Vertically integrated production\n";
        cout << "   - Minimum 5 years production history\n";
        cout << "   - Examples: Longi, JinkoSolar, Canadian Solar\n\n";

        cout << "2. Tier-2 Manufacturers\n";
        cout << "   - Partially automated production\n";
        cout << "   - 2-5 years production history\n";
        cout << "   - Limited vertical integration\n\n";

        cout << "3. Tier-3 Manufacturers (Not Recommended)\n";
        cout << "   - Manual production\n";
        cout << "   - New to the industry\n";
        cout << "   - Higher failure rates\n\n";

        cout << "Quality Certifications to Look For:\n";
        cout << "- IEC 61215 for design qualification\n";
        cout << "- IEC 61730 for safety qualification\n";
        cout << "- ISO 9001 for quality management\n";
        cout << "- UL certification for additional safety\n\n";
    }

    void displayInstallationRequirements() {
        cout << "\nInstallation Requirements and Guidelines:\n";
        cout << "====================================\n\n";

        cout << "1. Structural Requirements:\n";
        cout << "   - Roof load capacity: minimum 25kg/m²\n";
        cout << "   - Roof age: less than 15 years recommended\n";
        cout << "   - Orientation: South-facing preferred\n";
        cout << "   - Tilt angle: 25-35 degrees optimal\n\n";

        cout << "2. Legal Requirements:\n";
        cout << "   - AEDB registration\n";
        cout << "   - Local authority NOC\n";
        cout << "   - DISCO approval for net metering\n";
        cout << "   - Building safety certificate\n\n";

        cout << "3. Technical Requirements:\n";
        cout << "   - Earthing system: < 5 ohm resistance\n";
        cout << "   - Cable specifications: DC 6mm², AC 10mm²\n";
        cout << "   - Lightning protection system\n";
        cout << "   - Surge protection devices\n\n";
    }

    void displayWarrantyInformation() {
        cout << "\nWarranty and Insurance Information:\n";
        cout << "===============================\n\n";

        cout << "Standard Warranty Coverage:\n";
        cout << "1. Solar Panels:\n";
        cout << "   - Performance warranty: 25 years\n";
        cout << "   - Product warranty: 10-12 years\n";
        cout << "   - Guaranteed output: 90% after 10 years\n";
        cout << "   - Minimum output: 80% after 25 years\n\n";

        cout << "2. Inverters:\n";
        cout << "   - Standard warranty: 5-10 years\n";
        cout << "   - Extended warranty available\n";
        cout << "   - Online monitoring system\n\n";

        cout << "3. Batteries:\n";
        cout << "   - Lithium: 10 years warranty\n";
        cout << "   - Lead-acid: 3-5 years warranty\n";
        cout << "   - Cycle life guarantee\n\n";

        cout << "Insurance Options:\n";
        cout << "- Equipment insurance: 0.5% of system cost annually\n";
        cout << "- Performance guarantee insurance available\n";
        cout << "- Natural disaster coverage recommended\n\n";
    }

    void displayEquipmentOptions() {
        cout << "\nAvailable Solar Panels:\n";
        cout << "=====================\n";
        for (size_t i = 0; i < availablePanels.size(); i++) {
            const auto& panel = availablePanels[i];
            cout << i + 1 << ". " << panel.brand << " " << panel.type << "\n";
            cout << "   - Wattage: " << panel.wattage << "W\n";
            cout << "   - Efficiency: " << panel.efficiency << "%\n";
            cout << "   - Cost: PKR " << panel.cost << "\n";
            cout << "   - Warranty: " << panel.warrantyYears << " years\n\n";
        }

        cout << "\nAvailable Inverters:\n";
        cout << "==================\n";
        for (size_t i = 0; i < availableInverters.size(); i++) {
            const auto& inverter = availableInverters[i];
            cout << i + 1 << ". " << inverter.brand << " " << inverter.type << "\n";
            cout << "   - Capacity: " << inverter.capacity << "W\n";
            cout << "   - Efficiency: " << inverter.efficiency << "%\n";
            cout << "   - Cost: PKR " << inverter.cost << "\n";
            cout << "   - Warranty: " << inverter.warrantyYears << " years\n\n";
        }

        cout << "\nAvailable Batteries:\n";
        cout << "==================\n";
        for (size_t i = 0; i < availableBatteries.size(); i++) {
            const auto& battery = availableBatteries[i];
            cout << i + 1 << ". " << battery.brand << " " << battery.type << "\n";
            cout << "   - Capacity: " << battery.capacity << "Ah\n";
            cout << "   - Voltage: " << battery.voltage << "V\n";
            cout << "   - Cost: PKR " << battery.cost << "\n";
            cout << "   - Warranty: " << battery.warrantyYears << " years\n";
            cout << "   - Cycle Life: " << battery.cycleLife << " cycles\n\n";
        }
    }

    void selectEquipment() {
        int choice;

        cout << "\nSelect Solar Panel (1-" << availablePanels.size() << "): ";
        cin >> choice;
        selectedPanel = availablePanels[choice - 1];

        cout << "Select Inverter (1-" << availableInverters.size() << "): ";
        cin >> choice;
        selectedInverter = availableInverters[choice - 1];

        cout << "Select Battery (1-" << availableBatteries.size() << "): ";
        cin >> choice;
        selectedBattery = availableBatteries[choice - 1];

        // Update system costs based on selections
        updateSystemCosts();
    }

    void updateSystemCosts() {
        double installationCost;
        if (recommendedSystem.numPanels <= 8) {
            installationCost = 33600.0;  // 28000 * 1.20 (Small system)
        }
        else if (recommendedSystem.numPanels <= 16) {
            installationCost = 45600.0;  // 38000 * 1.20 (Medium system)
        }
        else {
            installationCost = 57600.0;  // 48000 * 1.20 (Large system)
        }

        // Calculate total system cost with updated component prices
        recommendedSystem.totalCost =
            (selectedPanel.cost * recommendedSystem.numPanels) +
            (selectedBattery.cost * recommendedSystem.numBatteries) +
            selectedInverter.cost +
            installationCost;

        // Update generation calculation with latest efficiency factors
        double temperatureDerating = 0.97; // Temperature impact
        double dustDerating = 0.95;        // Dust/pollution impact
        double wiringLosses = 0.98;        // Cable losses

        recommendedSystem.dailyGeneration =
            (selectedPanel.wattage / 1000.0) *
            (selectedPanel.efficiency / 100.0) *
            AVERAGE_SUNLIGHT_HOURS *
            recommendedSystem.numPanels *
            temperatureDerating *
            dustDerating *
            wiringLosses;
    }

    void displaySelectedEquipment() {
        cout << "\nSelected Equipment Configuration:\n";
        cout << "==============================\n";
        cout << "Solar Panel:\n";
        cout << "- " << selectedPanel.brand << " " << selectedPanel.type << "\n";
        cout << "- " << selectedPanel.wattage << "W, " << selectedPanel.efficiency << "% efficiency\n";
        cout << "- Warranty: " << selectedPanel.warrantyYears << " years\n\n";

        cout << "Inverter:\n";
        cout << "- " << selectedInverter.brand << " " << selectedInverter.type << "\n";
        cout << "- " << selectedInverter.capacity << "W, " << selectedInverter.efficiency << "% efficiency\n";
        cout << "- Warranty: " << selectedInverter.warrantyYears << " years\n\n";

        cout << "Battery:\n";
        cout << "- " << selectedBattery.brand << " " << selectedBattery.type << "\n";
        cout << "- " << selectedBattery.capacity << "Ah, " << selectedBattery.voltage << "V\n";
        cout << "- Cycle Life: " << selectedBattery.cycleLife << " cycles\n";
        cout << "- Warranty: " << selectedBattery.warrantyYears << " years\n\n";
    }

    void displayDashboard() {
        UIHelper::printHeader("Solar System Dashboard");

        cout << Color::CYAN << "System Overview:\n" << Color::RESET;
        cout << "├─ Daily Generation: " << fixed << setprecision(2)
            << recommendedSystem.dailyGeneration << " kWh\n";
        cout << "├─ System Size: " << recommendedSystem.numPanels * selectedPanel.wattage << "W\n";
        cout << "└─ Battery Capacity: " << recommendedSystem.numBatteries * selectedBattery.capacity
            << "Ah\n\n";

        simulateSystemPerformance();
    }

    void simulateSystemPerformance() {
        vector<double> hourlyGeneration(24, 0.0);
        for (int hour = 6; hour < 18; ++hour) {
            double peakOutput = sin((hour - 6) * M_PI / 12);
            hourlyGeneration[hour] = recommendedSystem.dailyGeneration * peakOutput / 6.0;
        }

        cout << "Hourly Generation Pattern:\n";
        for (int hour = 0; hour < 24; ++hour) {
            cout << setw(2) << hour << ":00 ";
            int bars = hourlyGeneration[hour] * 50;
            cout << Color::GREEN << string(bars, '|') << Color::RESET
                << " " << fixed << setprecision(2) << hourlyGeneration[hour] << " kWh\n";
        }
    }

    void displaySimplifiedComparison() {
        UIHelper::printHeader("Simple Cost Comparison (Monthly)");

        // Calculate monthly costs
        double monthlyGridCost = totalDailyConsumption * 30 * WAPDA_TARIFF;
        double monthlyGridWithTaxes = monthlyGridCost * (1 + GST + ELECTRICITY_DUTY + QUARTERLY_TAX);

        double generatorHours = 6; // Average loadshedding hours
        double generatorFuelCost = totalDailyConsumption * generatorHours / 24 * 30 *
            GENERATOR_FUEL_PER_KWH * GENERATOR_FUEL_COST;

        double solarMonthlyCost = 2000; // Basic maintenance
        double solarLoanPayment = recommendedSystem.totalCost / (12 * 5); // 5-year simple division

        cout << Color::CYAN << "Monthly Cost Breakdown:\n" << Color::RESET;
        cout << "----------------------------------------\n";
        displayFormattedCost("Grid Electricity:", monthlyGridWithTaxes);
        displayFormattedCost("Generator + Grid:", monthlyGridWithTaxes + generatorFuelCost);
        displayFormattedCost("Solar System:", solarMonthlyCost + solarLoanPayment);

        // Show simple payback period
        double monthlySavings = monthlyGridWithTaxes - solarMonthlyCost;
        double paybackMonths = recommendedSystem.totalCost / monthlySavings;

        cout << "\n" << Color::YELLOW << "Quick Analysis:" << Color::RESET << "\n";
        cout << "• System pays for itself in: " << fixed << setprecision(1)
            << paybackMonths / 12 << " years\n";
        cout << "• Monthly savings after payback: PKR "
            << fixed << setprecision(0) << monthlySavings << "\n";

        // Simple recommendation
        cout << "\n" << Color::GREEN << "Recommendation:" << Color::RESET << "\n";
        if (paybackMonths < 48) {
            cout << "✓ HIGHLY RECOMMENDED: Quick payback period\n";
        }
        else if (paybackMonths < 72) {
            cout << "✓ RECOMMENDED: Good long-term investment\n";
        }
        else {
            cout << "? CONSIDER: Long payback period, but still beneficial\n";
        }
    }

    void displayLoadSheddingImpact() {
        UIHelper::printHeader("Load Shedding Impact Analysis");

        cout << Color::CYAN << "Current Load Shedding Scenarios:\n" << Color::RESET;
        cout << "----------------------------------------\n";

        vector<int> loadSheddingHours = { 2, 4, 6, 8 };
        for (int hours : loadSheddingHours) {
            double generatorCost = totalDailyConsumption * (hours / 24.0) * 30 *
                GENERATOR_FUEL_PER_KWH * GENERATOR_FUEL_COST;
            cout << hours << " hours daily:\n";
            cout << "  • Generator fuel cost: PKR " << fixed << setprecision(0)
                << generatorCost << "/month\n";
            cout << "  • Business/work hours lost without backup\n";
            cout << "  • Appliance damage risk from fluctuations\n\n";
        }

        cout << Color::GREEN << "Solar Advantage:" << Color::RESET << "\n";
        cout << "• No interruption in power supply\n";
        cout << "• Protection from future load shedding increases\n";
        cout << "• Stable voltage output for sensitive equipment\n";
    }

    void displaySampleSystemCosts() {
        UIHelper::printHeader("Sample Solar System Packages (2025 Projected Prices)");

        cout << Color::CYAN << "1. Basic Home System (3-4 kW):\n" << Color::RESET;
        cout << "• 8 x 410W Panels:          PKR 285,120\n";
        cout << "• 5kW Inverter:             PKR 115,000\n";    // Increased by 25%
        cout << "• 2 x 200Ah Batteries:      PKR 93,600\n";
        cout << "• Installation & Wiring:     PKR 33,600\n";    // Increased by 20%
        cout << "Total Package:              PKR 527,320\n\n";

        cout << Color::CYAN << "2. Standard Home System (5-6 kW):\n" << Color::RESET;
        cout << "• 12 x 410W Panels:         PKR 427,680\n";
        cout << "• 5kW Hybrid Inverter:      PKR 135,000\n";    // Increased by 25%
        cout << "• 4 x 200Ah Batteries:      PKR 187,200\n";
        cout << "• Installation & Wiring:     PKR 45,600\n";    // Increased by 20%
        cout << "Total Package:              PKR 795,480\n\n";

        cout << Color::CYAN << "3. Premium Home System (8-10 kW):\n" << Color::RESET;
        cout << "• 20 x 410W Panels:         PKR 712,800\n";
        cout << "• 10kW Hybrid Inverter:     PKR 193,750\n";    // Increased by 25%
        cout << "• 6 x 200Ah Batteries:      PKR 280,800\n";
        cout << "• Installation & Wiring:     PKR 57,600\n";    // Increased by 20%
        cout << "Total Package:              PKR 1,244,950\n\n";

        cout << Color::YELLOW << "Important Notes for 2025:" << Color::RESET << "\n";
        cout << "• Updated prices reflect latest market changes:\n";
        cout << "  - Inverters: 25% increase due to demand\n";
        cout << "  - Installation: 20% increase (labor & materials)\n";
        cout << "  - Solar Panels: Previous rates maintained\n";
        cout << "  - Batteries: Previous rates maintained\n";
        cout << "• Prices include all taxes and duties\n";
        cout << "• Bulk purchase discounts available\n";
        cout << "• Prices may vary based on location and complexity of installation\n";
    }
};

int main() {
    SolarCalculator calculator;
    char choice;

    calculator.displayWelcomeMessage();
    calculator.displaySolarBasics();

    calculator.displayProgressBar("Loading equipment database");
    calculator.displayEquipmentOptions();

    cout << "\nWould you like to select specific equipment? (y/n): ";
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        calculator.selectEquipment();
        calculator.displaySelectedEquipment();
    }

    calculator.displayProgressBar("Loading solar panel information");
    calculator.displayDetailedPanelInfo();

    cout << "\nWould you like to learn about net metering in Pakistan? (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y') {
        calculator.displayNetMeteringGuide();
    }

    calculator.displayProgressBar("Analyzing location data");
    calculator.getLocationData();

    calculator.displayProgressBar("Processing appliance data");
    calculator.inputApplianceData();

    calculator.displayProgressBar("Generating comprehensive report");
    calculator.generateFullReport();

    cout << "\nWould you like to see seasonal performance analysis? (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y') {
        calculator.displaySeasonalAnalysis();
    }

    cout << "\nWould you like to see the recommended maintenance schedule? (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y') {
        calculator.displayMaintenanceSchedule();
    }

    calculator.displayFinancingOptions();

    cout << "\nWould you like to see electricity tariff trends? (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y') {
        calculator.displayTariffTrends();
    }

    cout << "\nWould you like to view quality guidelines for solar equipment? (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y') {
        calculator.displayQualityGuidelines();
    }

    cout << "\nWould you like to see installation requirements? (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y') {
        calculator.displayInstallationRequirements();
    }

    cout << "\nWould you like to view warranty information? (y/n): ";
    cin >> choice;
    cin.ignore();
    if (choice == 'y' || choice == 'Y') {
        calculator.displayWarrantyInformation();
    }

    cout << "\nThank you for using the Solar Energy Feasibility Calculator!\n";
    cout << "For actual installation, please consult with certified solar providers.\n";

    // Add contact information for certified installers
    cout << "\nRecommended Solar Installers in Pakistan:\n";
    cout << "====================================\n";
    cout << "1. Tesla Industries\n";
    cout << "   Phone: 0800-00000\n";
    cout << "   Website: www.teslaindustries.pk\n\n";

    cout << "2. Zorays Solar\n";
    cout << "   Phone: 0800-00000\n";
    cout << "   Website: www.zorays.com\n\n";

    cout << "3. Nizam Energy\n";
    cout << "   Phone: 0800-00000\n";
    cout << "   Website: www.nizamenergy.com\n\n";

    calculator.displayDashboard();

    calculator.displaySimplifiedComparison();
    calculator.displayLoadSheddingImpact();

    return 0;
}
