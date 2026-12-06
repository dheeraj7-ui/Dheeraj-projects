
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
using namespace std;


class Property {
protected:
    string ownerName;
    double area;
    double zoneFactor;
    bool earlyPayment;
    bool seniorCitizen;
    int lateDays;

public:
    Property(string name, double a, double zone,
             bool early, bool senior, int days) {

        if (name.empty())
            throw invalid_argument("Owner name cannot be empty!");

        if (a <= 0)
            throw invalid_argument("Area must be positive!");

        if (zone <= 0)
            throw invalid_argument("Zone factor must be positive!");

        if (days < 0)
            throw invalid_argument("Late days cannot be negative!");

        ownerName = name;
        area = a;
        zoneFactor = zone;
        earlyPayment = early;
        seniorCitizen = senior;
        lateDays = days;
    }

    
    virtual double tax() = 0;

    
    double calculateFinalTax(double baseTax) {
        double amount = baseTax;

        if (earlyPayment)
            amount -= baseTax * 0.10; 

        if (seniorCitizen)
            amount -= baseTax * 0.05; 

        if (lateDays > 0)
            amount += amount * 0.02 * lateDays; 

        return amount;
    }

    
    void displayTax(double amount) {
        cout << "\n--- TAX SUMMARY ---\n";
        cout << "Owner: " << ownerName << endl;
        cout << "Payable Tax: Rs. "<< fixed << setprecision(2) << amount << endl;
    }

    
    void displayTax(double amount, double baseTax,
                    string propertyType) {
        cout << "\n========== TAX RECEIPT ==========\n";
        cout << "Property Type : " << propertyType << endl;
        cout << "Owner Name    : " << ownerName << endl;
        cout << "Area          : " << area << " sq. ft.\n";
        cout << "Zone Factor   : " << zoneFactor << endl;
        cout << "Base Tax      : Rs. " << baseTax << endl;

        if (earlyPayment)
            cout << "Early Rebate  : 10%\n";

        if (seniorCitizen)
            cout << "Senior Rebate : 5%\n";

        if (lateDays > 0)
            cout << "Late Penalty  : 2% per day (" 
                 << lateDays << " days)\n";

        cout << "Final Tax     : Rs. " << amount << endl;
        cout << "=================================\n";
    }

    virtual string getType() = 0;

    virtual ~Property() {}
};

// Residential Property
class ResidentialProperty : public Property {
public:
    using Property::Property;

    double tax() override {
        double base = area * 5 * zoneFactor;
        return calculateFinalTax(base);
    }

    string getType() override {
        return "Residential";
    }
};

// Commercial Property
class CommercialProperty : public Property {
public:
    using Property::Property;

    double tax() override {
        double base = area * 10 * zoneFactor;
        return calculateFinalTax(base);
    }

    string getType() override {
        return "Commercial";
    }
};

// Industrial Property
class IndustrialProperty : public Property {
public:
    using Property::Property;

    double tax() override {
        double base = area * 15 * zoneFactor;
        return calculateFinalTax(base);
    }

    string getType() override {
        return "Industrial";
    }
};

// Tax Office Class
class TaxOffice {
public:
    void processProperty(Property* p) {
        double baseTax = 0;

       
        double finalTax = p->tax();

        cout << "\nProcessing " << p->getType()
             << " Property...\n";

        p->displayTax(finalTax);
    }
};

int main() {
    try {
        ResidentialProperty r(
            "Dheeraj", 1200, 1.0, true, true, 0
        );

        CommercialProperty c(
            "Billu Bhansda", 2000, 1.5, false, false, 3
        );

        IndustrialProperty i(
            "Latthan", 3000, 1.2, true, false, 2
        );

        TaxOffice office;

        // Summary receipts
        office.processProperty(&r);
        office.processProperty(&c);
        office.processProperty(&i);

        // Detailed receipts
        cout << "\n\nDETAILED RECEIPTS\n";

        r.displayTax(r.tax(), 6000, r.getType());
        c.displayTax(c.tax(), 30000, c.getType());
        i.displayTax(i.tax(), 54000, i.getType());

    }
    catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
