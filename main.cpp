#include <iostream>
#include <string>
#include <vector>
using namespace std;
class Device
{
protected:
    int deviceID;
    string deviceName;
    bool isOn;

public:
    Device(int id, string name)
    {
        this->deviceID = id;
        this->deviceName = name;
        this->isOn = false;
    }

    virtual ~Device() {};

    int getDeviceID() const
    {
        return deviceID;
    }
    string getDeviceName() const
    {
        return deviceName;
    }
    bool getIsOn() const
    {
        return isOn;
    }
    virtual void TurnOn()
    {
        this->isOn = true;
        cout << "Turn on: " << deviceName << endl;
    }
    virtual void TurnOff()
    {
        this->isOn = false;
        cout << "Turn off: " << deviceName << endl;
    }
    virtual void displayStatus() const = 0;

    virtual double calculateEnergyUsage(double hours) const = 0;
};

class Light : public Device
{
private:
    int brightness;

public:
    Light(int id, string name, int brightness)
        : Device(id, name)
    {
        this->brightness = 50;
        setBrightness(brightness);
    }
    void setBrightness(int b)
    {
        if (b >= 0 && b <= 100)
        {
            brightness = b;
        }
        else
        {
            cout << "Invalid brightness! Range: 0-100." << endl;
        }
    }
    int getBrightness() const
    {
        return brightness;
    }
    void displayStatus() const override
    {
        cout << "\nDevice ID: " << deviceID << endl;
        cout << "Name: " << deviceName << endl;
        cout << "Power: " << (isOn ? "ON" : "OFF") << endl;
        cout << "Brightness: " << brightness << "%" << endl;
    }
    double calculateEnergyUsage(double hours) const override
    {
        if (!isOn || hours <= 0)
        {
            return 0;
        }

        double power = 10.0 * brightness / 100.0;

        return (power * hours) / 1000.0;
    }
};
class Fan : public Device
{
private:
    int speed;

public:
    Fan(int id, string name, int s)
        : Device(id, name)
    {
        speed = 1;
        setSpeed(s);
    }

    void setSpeed(int s)
    {
        if (s >= 1 && s <= 5)
        {
            speed = s;
        }
        else
        {
            cout << "Invalid speed! Range: 1-5." << endl;
        }
    }

    int getSpeed() const
    {
        return speed;
    }

    void displayStatus() const override
    {
        cout << "\nDevice ID: " << deviceID << endl;
        cout << "Name: " << deviceName << endl;
        cout << "Power: " << (isOn ? "ON" : "OFF") << endl;
        cout << "Speed: " << speed << endl;
    }

    double calculateEnergyUsage(double hours) const override
    {
        if (!isOn || hours <= 0)
        {
            return 0;
        }

        double power = 75.0 * speed / 5.0;

        return (power * hours) / 1000.0;
    }
};
class AirConditioner : public Device
{
private:
    int targetTemperature;

public:
    AirConditioner(int id, string name, int temp)
        : Device(id, name)
    {
        targetTemperature = 24;
        setTemperature(temp);
    }

    void setTemperature(int temp)
    {
        if (temp >= 16 && temp <= 30)
        {
            targetTemperature = temp;
        }
        else
        {
            cout << "Invalid temperature! Range: 16-30." << endl;
        }
    }

    int getTemperature() const
    {
        return targetTemperature;
    }

    void displayStatus() const override
    {
        cout << "\nDevice ID: " << deviceID << endl;
        cout << "Name: " << deviceName << endl;
        cout << "Power: " << (isOn ? "ON" : "OFF") << endl;
        cout << "Target Temperature: "
             << targetTemperature << " C" << endl;
    }

    double calculateEnergyUsage(double hours) const override
    {
        if (!isOn || hours <= 0)
        {
            return 0;
        }

        double power = 1500.0 + (24 - targetTemperature) * 100.0;

        return (power * hours) / 1000.0;
    }
};
class SmartHome
{
private:
    vector<Device *> devices;

public:
    ~SmartHome()
    {
        for (auto device : devices)
        {
            delete device;
        }
        devices.clear();
    }

    bool addDevice(Device *device)
    {
        if (device == nullptr)
        {
            cout << "Invalid device!" << endl;
            return false;
        }

        if (device->getDeviceName().empty())
        {
            cout << "Device name cannot be empty!" << endl;
            return false;
        }

        if (findDevice(device->getDeviceID()) != nullptr)
        {
            cout << "Device ID already exists!" << endl;
            return false;
        }

        devices.push_back(device);
        cout << "Device added successfully!" << endl;
        return true;
    }

    Device *findDevice(int id) const
    {
        for (auto device : devices)
        {
            if (device->getDeviceID() == id)
            {
                return device;
            }
        }
        return nullptr;
    }

    void turnOnDevice(int id)
    {
        Device *device = findDevice(id);

        if (device != nullptr)
        {
            device->TurnOn();
        }
        else
        {
            cout << "Device not found!" << endl;
        }
    }

    void turnOffDevice(int id)
    {
        Device *device = findDevice(id);

        if (device != nullptr)
        {
            device->TurnOff();
        }
        else
        {
            cout << "Device not found!" << endl;
        }
    }

    void displayAllDevices() const
    {
        if (devices.empty())
        {
            cout << "No devices available!" << endl;
            return;
        }

        for (auto device : devices)
        {
            device->displayStatus();
        }
    }

    double calculateTotalEnergyUsage(double hours) const
    {
        double total = 0;

        for (auto device : devices)
        {
            total += device->calculateEnergyUsage(hours);
        }

        return total;
    }
};
int main()
{

    SmartHome home;

    home.addDevice(new Light(101, "Bedroom Light", 70));
    home.addDevice(new Fan(102, "Ceiling Fan", 3));
    home.addDevice(new AirConditioner(103, "Room AC", 24));

    Device *duplicate = new Light(101, "Kitchen Light", 50);

    if (!home.addDevice(duplicate))
    {
        delete duplicate;
    }

    Device *invalid = new Fan(104, "", 2);

    if (!home.addDevice(invalid))
    {
        delete invalid;
    }

    cout << "\n--- Initial Device Status ---\n";
    home.displayAllDevices();

    cout << "\n--- Turning Devices ON ---\n";
    home.turnOnDevice(101);
    home.turnOnDevice(102);
    home.turnOnDevice(103);

    cout << "\n--- Testing Device Settings ---\n";

    Light *light = dynamic_cast<Light *>(home.findDevice(101));

    if (light != nullptr)
    {
        light->setBrightness(90);
        light->setBrightness(150); // Invalid
    }

    Fan *fan = dynamic_cast<Fan *>(home.findDevice(102));

    if (fan != nullptr)
    {
        fan->setSpeed(5);
        fan->setSpeed(8); // Invalid
    }

    AirConditioner *ac =
        dynamic_cast<AirConditioner *>(home.findDevice(103));

    if (ac != nullptr)
    {
        ac->setTemperature(22);
        ac->setTemperature(35); // Invalid
    }

    // 7. Display updated status
    cout << "\n--- Updated Device Status ---\n";
    home.displayAllDevices();

    // 8. Calculate individual energy usage
    double hours = 5;

    cout << "\n--- Individual Energy Usage ---\n";

    Device *d1 = home.findDevice(101);
    Device *d2 = home.findDevice(102);
    Device *d3 = home.findDevice(103);

    if (d1 != nullptr)
    {
        cout << "Light: "
             << d1->calculateEnergyUsage(hours)
             << " kWh" << endl;
    }

    if (d2 != nullptr)
    {
        cout << "Fan: "
             << d2->calculateEnergyUsage(hours)
             << " kWh" << endl;
    }

    if (d3 != nullptr)
    {
        cout << "AC: "
             << d3->calculateEnergyUsage(hours)
             << " kWh" << endl;
    }

    // 9. Calculate total energy usage
    cout << "\nTotal Energy Usage: "
         << home.calculateTotalEnergyUsage(hours)
         << " kWh" << endl;

    // 10. Turn devices OFF
    cout << "\n--- Turning Devices OFF ---\n";
    home.turnOffDevice(101);
    home.turnOffDevice(102);
    home.turnOffDevice(103);

    // 11. Verify zero energy consumption
    cout << "\nEnergy Usage After Turning OFF: "
         << home.calculateTotalEnergyUsage(hours)
         << " kWh" << endl;

    // 12. Test nonexistent device
    home.turnOnDevice(999);

    // 13. Display final status
    cout << "\n--- Final Device Status ---\n";
    home.displayAllDevices();

    return 0;
}