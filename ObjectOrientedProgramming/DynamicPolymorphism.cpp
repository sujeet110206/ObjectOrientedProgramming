#include<iostream>
#include<string>
using namespace std;

class Car {
protected:
    string brand;
    string model;
    bool isEngineOn;
    int currentSpeed;

public:
    Car(string brand, string model) {
        this->brand = brand;
        this->model = model;
        this->isEngineOn = false;
        this->currentSpeed = 0;
    }

    // Common Methods for all cars
    void startEngine() {
        isEngineOn = true;
        cout << brand << " " << model << " " << " : Engine started." << endl;
    }

    void stopEngine() {
        isEngineOn = false;
        currentSpeed = 0;
        cout << brand << " " << model << " " << " : Engine turned off." << endl;
    }

    void accelerate() {
        if (!isEngineOn) {
            cout << brand << " " << model << " : Engine is off! Cannot accelerate." << endl;
            return;
        }
        currentSpeed += 20;
        cout << brand << " " << model << " : Accelerating to " << currentSpeed << "km/h" << endl;
    }

    void brake() {
        currentSpeed -= 20;
        if (currentSpeed < 0) {
            currentSpeed = 0;
        }
        cout << brand << " " << model << " : Braking Speed is now " << currentSpeed << "km/h" << endl;
    }

    virtual void accelerate() = 0; // Abstract method for Dynamic Polymorphism
    virtual void brake() = 0; // Abstract method for Dynamic Polymorphism
    virtual ~Car() {} // Virtual destructor
};

class ManualCar : public Car { // Inherit from Car
private:
    int currentGear; // Specificto Manual Car.

public:
    ManualCar(string brand, string model) : Car(brand, model) {
        this->currentGear = 0;
    }

    // Specialized method for Manual Car
    void shiftGear(int gear) {
        currentGear = gear;
        cout << brand << " " << model << " : Shifted to gear " << currentGear << endl;
    }

    // Overriding accelerate - Dynamic polymorphism
    void accelerate() {
        if (!isEngineOn) {
            cout << brand << " " << model << " : Cannot accelerate! Engine is off. " << currentSpeed << endl;
            return;
        }
        currentSpeed += 20;
        cout << brand << " " << model << " : Accelerate to " << currentGear << " km/h" << endl;
    }

    // Overriding brake - Dynamic polymorphism
    void brake() {
        currentSpeed -= 20;
        if (currentSpeed < 0) {
            currentSpeed = 0;
        }
        cout << brand << " " << model << " : Braking! Speed is now " << currentGear << " km/h" << endl;
    }
};

class ElectricCar : public Car { // Inherits from Car
private:
    int batterLevel; 

public: 
    ElectricCar(string brand, string model) : Car(brand, model) {
        this->batterLevel = 100;
    }

    // specialized method for Electric Car
    void chargeBattery() {
        batterLevel = 100;
        cout << brand << " " << model << " : Battery fully charged " << endl;
    }

    // Overriding accelerate - Dynamic polymorphism
    void accelerate() {
        if (!isEngineOn) {
            cout << brand << " " << model << " : Cannot accelerate! Engine is off. " << currentSpeed << endl;
            return;
        }
        if (batterLevel <= 0) {
            cout << brand << " " << model << " : Battery dead! Cannot accelerate." << endl;
            return;
        }
        batterLevel -= 10;
        currentSpeed += 15;
        cout << brand << " " << model << " : Accelerate to " << currentSpeed << " km/h. Battery at " << batterLevel << "%." << endl;
    }

    // Overriding brake - Dynamic polymorphism
    void brake() {
        currentSpeed -= 15;
        if (currentSpeed < 0) {
            currentSpeed = 0;
        }
        cout << brand << " " << model << " : Regenerative braking! Speed is now " << currentSpeed << " km/h. Battery at" << batterLevel << "%." << endl;
    }
};

// Main Method
int main() {
    ManualCar* myManualCar = new ManualCar("Suzuki", "WagonR");
    myManualCar->startEngine();
    myManualCar->accelerate();
    myManualCar->accelerate();
    myManualCar->brake();
    myManualCar->stopEngine();

    cout << "------------------------" << endl;

    ElectricCar* myElectricCar = new ElectricCar("Tesla", "Model S");
    myElectricCar->startEngine();
    myElectricCar->accelerate();
    myElectricCar->accelerate();
    myElectricCar->brake();
    myElectricCar->stopEngine();

    // Cleanup
    delete myManualCar;
    delete myElectricCar;

    return 0;
}