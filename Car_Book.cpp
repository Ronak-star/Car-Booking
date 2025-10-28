#include <iostream>
#include <string>
using namespace std;

class Car {
    string brand;
    string model;
    float price;

public:
    // Constructor
    Car(string b = "Unknown", string m = "Unknown", float p = 0.0) {
        brand = b;
        model = m;
        price = p;
    }

    // Function Overloading: show car details
    void showDetails() {
        cout << brand << " " << model << " - Rs. " << price << endl;
    }

    void showDetails(int serialNo) {
        cout << serialNo << ". " << brand << " " << model 
             << " - Rs. " << price << endl;
    }

    // Getters
    string getBrand() { return brand; }
    string getModel() { return model; }
    float getPrice() { return price; }

    // Friend function
    friend void displayBill(Car c, string color, string design);
};

// Friend function definition
void displayBill(Car c, string color, string design) {
    cout << "\n====== SECOND-HAND CAR PURCHASE BILL ======\n";
    cout << "Brand   : " << c.brand << endl;
    cout << "Model   : " << c.model << endl;
    cout << "Colour  : " << color << endl;
    cout << "Design  : " << design << endl;
    cout << "Price   : Rs. " << c.price << endl;
    cout << "GST (5%): Rs. " << c.price * 0.05 << endl;
    cout << "Total   : Rs. " << c.price + (c.price * 0.05) << endl;
    cout << "==========================================\n";
}

int main() {
    // Array of Objects
    Car cars[6] = {
        Car("Maruti", "Swift", 350000),
        Car("Hyundai", "i20", 420000),
        Car("Honda", "City", 550000),
        Car("Toyota", "Innova", 800000),
        Car("lamborgini", "hurracan", 480000),
        Car("Mahindra", "Scorpio", 750000)
    };

    float minPrice, maxPrice;
    cout << "Enter your budget (min and max price): ";
    cin >> minPrice >> maxPrice;

    cout << "\n===== AVAILABLE CARS WITHIN BUDGET =====\n";
    int availableCount = 0;
    for (int i = 0; i < 6; i++) {
        if (cars[i].getPrice() >= minPrice && cars[i].getPrice() <= maxPrice) {
            cars[i].showDetails(i + 1);
            availableCount++;
        }
    }

    if (availableCount == 0) {
        cout << "No cars available in this price range.\n";
        return 0;
    }

    int choice;
    cout << "\nEnter the number of the car you want to purchase: ";
    cin >> choice;

    if (choice >= 1 && choice <= 6 && 
        cars[choice - 1].getPrice() >= minPrice && cars[choice - 1].getPrice() <= maxPrice) {
        
        string color, design;
        cout << "Enter your preferred colour: ";
        cin >> color;

        cout << "Choose design (Standard/Sport/Luxury): ";
        cin >> design;

        Car selectedCar = cars[choice - 1];  // Object
        displayBill(selectedCar, color, design); // Friend function
    } 
    else {
        cout << "Invalid choice or car not in budget.\n";
    }

    return 0;
}