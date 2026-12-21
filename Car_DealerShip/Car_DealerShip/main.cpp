#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

class DealerShip {
protected:
    string customerName;
    string CNIC;
    string selectedCarID, carCompany, carName;
    double price = 0, monthlyPayment = 0, totalPayable = 0;
    double interestRate = 0.10;
    int months = 0;

    static void printCategory(string filename, string title) {
        ifstream infile(filename);
        if (!infile) {
            cout << "Error opening " << filename << endl;
            return;
        }
        string id, comp, cName;
        double cPrice;
        cout << "\n*** " << title << " ***\n";
        while (infile >> id >> comp >> cName >> cPrice) {
        cout << " " << id << " | " << comp << " " << cName << " | Pkr/." << fixed << setprecision(0) << cPrice << endl;
        }
        infile.close();
    }
    bool selectCarByID(string targetID) {
        string files[3] = { "Sedans.txt", "Trucks.txt", "Mini.txt" };
        for (int i = 0; i < 3; i++) {
            ifstream infile(files[i]);
            string id, comp, cName;
            double cPrice;
            while (infile >> id >> comp >> cName >> cPrice) {
                if (id == targetID) {
                    selectedCarID = id;
                    carCompany = comp;

                    carName = cName;
                    price = cPrice;
                    infile.close();
                    return true;
                }
            }
            infile.close();
        }
        return false;
    }
public:
    void saveRecordToFile(string planType) {
        ofstream outfile("DealerRecords.txt", ios::app);
        if (!outfile) {
            cout << "Error saving record to file.\n";
            return;
        }

        outfile << "========================================\n";
        outfile << "Plan Type: " << planType << endl;
        outfile << "Customer: " << customerName << " | CNIC: " << CNIC << endl;
        outfile << "Vehicle: " << carCompany << " " << carName << " [" << selectedCarID << "]\n";
        outfile << "Base Price: Pkr/." << fixed << setprecision(0) << price << endl;
        outfile << "Duration: " << months << " months\n";
        outfile << "Monthly Installment: Pkr/." << monthlyPayment << "\n";
        outfile << "Total Payable: Pkr/." << totalPayable << "\n";
        outfile << "========================================\n\n";

        outfile.close();
        cout << "Plan saved to DealerRecords.txt successfully!\n";
    }
    static void showOngoingPlans() {
        ifstream infile("DealerRecords.txt");
        if (!infile) {
            cout << "\nNo ongoing plans found yet (DealerRecords.txt does not exist).\n";
            return;
        }

        cout << "\n********* ALL ONGOING DEALERSHIP PLANS *********\n";
        string line;
        bool isEmpty = true;

        while (getline(infile, line)) {
            cout << line << endl;
            isEmpty = false;
        }

        if (isEmpty) {
            cout << "No ongoing plans recorded yet.\n";
        }

        infile.close();
    }

    static void showInventory() {
        cout << "========= WELCOME TO CAR DEALERSHIP =========\n";
        printCategory("Sedans.txt", "Sedans");
        printCategory("Trucks.txt", "4X4 Truck");
        printCategory("Mini.txt", "Mini");
    }
    DealerShip() {
        cout << "\nEnter your Name: ";
        getline(cin >> ws, customerName);
        cout << "Enter your CNIC: ";
        cin >> CNIC;

        while (true) {
            cout << "Enter the ID of the car you want to buy: ";
            cin >> selectedCarID;
            if (selectCarByID(selectedCarID)) {
                cout << "Selected: " << carCompany << " " << carName  << " Price: Pkr/." << fixed << setprecision(0) << price << "\n";
                break;
            }
            cout << "Invalid Car ID. Please try again.\n";
        }
    }

    virtual double calculateMonthlyPayment() = 0;
    virtual void displayDetails() = 0;
    virtual ~DealerShip() {}
};

class YearlyInstallment : public DealerShip {
private:
    int years;

public:
    YearlyInstallment() {
        while (true) {
            cout << "\nChoose Installment Tenure (5, 10, or 15 years): ";
            cin >> years;
            if (years == 5 || years == 10 || years == 15) {
                months = years * 12;
                break;
            }
            cout << "Invalid choice! Please select 5, 10, or 15.\n";
        }
        calculateMonthlyPayment();
    }

        double calculateMonthlyPayment() override {
            totalPayable = price + (price * interestRate * years);
            monthlyPayment = totalPayable / months;
            return monthlyPayment;
        }
        void displayDetails() override {
            cout << "\n========= YEARLY INSTALLMENT SUMMARY =========\n";
            cout << "Customer: " << customerName << " (CNIC: " << CNIC << ")\n";
            cout << "Vehicle: " << carCompany << " " << carName << " [" << selectedCarID << "]\n";
            cout << "original Price: Pkr/." << fixed << setprecision(0) << price << endl;
            cout << "Plan: " << years << " Years (" << months << " months)\n";
            cout << "Total Payable (with markup): Pkr/." << totalPayable << endl;
            cout << "Monthly Installment: Pkr/." << monthlyPayment << endl;
        }
    };

class CustomInstallment : public DealerShip {
public:
    CustomInstallment() {
        double maxTenureTotal = price + (price * interestRate * 15);
        double minMonthlyAllowed = maxTenureTotal / 180.0;

        while (true) {
            cout << "\nMinimum monthly installment (15-year limit): Pkr/."
                << fixed << setprecision(0) << minMonthlyAllowed << endl;
            cout << "Enter the monthly amount you can pay: Pkr/.";
            cin >> monthlyPayment;

            if (monthlyPayment >= minMonthlyAllowed && monthlyPayment <= price) {
                break;
            }
            cout << "Amount rejected! Your monthly payment must be at least Pkr/."<< minMonthlyAllowed << " so the plan does not exceed 15 years.\n";
        }
        calculateMonthlyPayment();
    }
    double calculateMonthlyPayment() override {
        months = (price * (1 + interestRate)) / monthlyPayment;
        if (months < 1) months = 1;
        totalPayable = monthlyPayment * months;
        return monthlyPayment;
    }
    void displayDetails() override {
        cout << "\n========= CUSTOM INSTALLMENT SUMMARY =========\n";
        cout << "Customer: " << customerName << " (CNIC: " << CNIC << ")\n";
        cout << "Vehicle: " << carCompany << " " << carName << " [" << selectedCarID << "]\n";
        cout << "Original Price: Pkr/." << fixed << setprecision(0) << price << endl;
        cout << "Your Monthly Payment: Pkr/." << monthlyPayment << endl;
        cout << "Estimated Duration: " << months << " months\n";
        cout << "Total Payable: Pkr/." << totalPayable << endl;
    }
};
int main() {
    DealerShip::showInventory();
    int choice;
    while (true) {
    cout << "\nSelect Installment Plan Type:\n";
    cout << "1. Yearly Plan (5, 10, or 15 Years)\n";
    cout << "2. Custom Monthly Budget Plan\n";
    cout << "3. Show Ongoing Plans\n";
    cout << "4. Exit\n";
    cout << "Enter choice (1, 2, 3, or 4): ";
    cin >> choice;

    if (choice == 4) {
        cout << "Exiting the program. Goodbye!\n";
        break;
    }
    else if (choice == 3) {
        DealerShip::showOngoingPlans();
        continue;
    }
    if (choice == 1 || choice == 2) {
        DealerShip* CustomerPlan = nullptr;

        if (choice == 1) {
            CustomerPlan = new YearlyInstallment();
            CustomerPlan->displayDetails();
            CustomerPlan->saveRecordToFile("Yearly Installment Plan");
        }

        if (choice == 2) {
            CustomerPlan = new CustomInstallment();
            CustomerPlan->displayDetails();
            CustomerPlan->saveRecordToFile("Custom Monthly Budget Plan");
        }
        else {
            cout << "Invalid Choice, Try Again!" << endl;
        }
        delete CustomerPlan;

    }
}
    return 0;
}