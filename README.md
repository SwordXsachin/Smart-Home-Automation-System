# Smart Home Automation System (C++)

Smart Home Automation System is a console application written in C++17. It lets the user control a small set of virtual home devices (a light, a fan, a thermostat and a security system) from a text menu, and it remembers the device settings between runs.

> This is a learning project made to practice Object-Oriented Programming in C++. It does not connect to any real home appliance or hardware.

## Features

- **View devices:** see every device with its ID, type, ON/OFF status and current setting.
- **Light:** turn on/off and set the brightness (0-100%).
- **Fan:** turn on/off and set the speed (0-5).
- **Thermostat:** turn on/off and set the temperature (16-30 °C).
- **Security system:** arm, disarm, trigger the alarm (only when armed) and reset the alarm.
- **Save and load:** settings are saved to `smart_home_data.txt` and loaded automatically the next time the program starts.
- **Input checking:** wrong menu input is handled safely, and values outside the allowed range are limited to the nearest valid value.

## Devices

The program starts with these four devices:

| ID | Name                | Type            | Setting                  | Default |
| -- | ------------------- | --------------- | ------------------------ | ------- |
| 1  | Living Room Light   | Light           | Brightness 0-100%        | 70%     |
| 2  | Bedroom Fan         | Fan             | Speed 0-5                | 2       |
| 3  | Main Thermostat     | Thermostat      | Temperature 16-30 °C     | 24.0 °C |
| 4  | Front Door Security | Security System | Alarm: Normal/Triggered  | Normal  |

## How it works

1. `Device` is an abstract base class. It stores the `id`, `name` and ON/OFF state, and it declares the functions every device must have.
2. `Light`, `Fan`, `Thermostat` and `SecuritySystem` inherit from `Device`. Each one adds its own setting and overrides `display()` and `saveLine()`.
3. `SmartHomeController` owns all the devices in a `std::vector<std::unique_ptr<Device>>` and runs the main menu loop.
4. When the user controls a device, the controller uses `dynamic_cast` to find out which type it is and shows the matching options.
5. On save, every device writes one line to the data file. On start, the controller reads that file and restores each device by its ID.

### Concepts used

- Classes, inheritance and polymorphism (`virtual` and `override`)
- Abstract class with pure virtual functions
- Encapsulation (`private` and `protected` members)
- Smart pointers (`std::unique_ptr`) and `std::make_unique`
- File handling with `std::ifstream` and `std::ofstream`
- `std::clamp` to keep values in a valid range
- Exception handling for a damaged save file

## Tech stack

- C++17 (standard library only, no extra libraries)
- Visual Studio 2022 (MSVC v143), or any compiler that supports C++17 such as g++ or clang++

## Project structure

```
SmartHomeAutomationSystem/
├── main.cpp                       Program entry point
├── Device.h / Device.cpp          Abstract base class
├── Light.h / Light.cpp            Light with brightness
├── Fan.h / Fan.cpp                Fan with speed
├── Thermostat.h / Thermostat.cpp  Thermostat with temperature
├── SecuritySystem.h / .cpp        Security system with alarm
├── SmartHomeController.h / .cpp   Menu, device control, save and load
├── SmartHomeAutomationSystem.sln      Visual Studio solution
├── SmartHomeAutomationSystem.vcxproj  Visual Studio project
└── README.md
```

## How to run

### Option 1: Visual Studio 2022 (Windows)

1. Extract the project folder.
2. Double-click `SmartHomeAutomationSystem.sln` to open it in Visual Studio.
3. If Visual Studio asks to retarget or upgrade the project, accept it.
4. Press `Ctrl + F5` to run without debugging (or `F5` to debug).

### Option 2: g++ (Linux, macOS, or Windows with MinGW)

1. Open a terminal in the project folder.

2. Compile all the `.cpp` files:

   ```
   g++ -std=c++17 -Wall -Wextra *.cpp -o smart_home
   ```

3. Run the program:

   ```
   ./smart_home
   ```

   On Windows with MinGW, run `smart_home.exe` instead.

## How to use

The main menu has four options:

| Choice | Action                                               |
| ------ | ---------------------------------------------------- |
| 1      | View all devices                                     |
| 2      | Control a device (enter its ID, then pick an action) |
| 3      | Save settings                                        |
| 0      | Save and exit                                        |

### Sample output

```
Welcome to the Smart Home Automation System!

========== SMART HOME AUTOMATION SYSTEM ==========
1. View all devices
2. Control a device
3. Save settings
0. Save and Exit
Enter choice: 1

--- Smart Home Devices ---
[1] Light - Living Room Light | Status: OFF | Brightness: 70%
[2] Fan - Bedroom Fan | Status: OFF | Speed: 2/5
[3] Thermostat - Main Thermostat | Status: OFF | Temperature: 24.0 C
[4] Security System - Front Door Security | Status: OFF | Alarm: Normal
```

Controlling a device (choice 2, then device ID 1):

```
Enter device ID: 1
1. Turn ON
2. Turn OFF
3. Set brightness (0-100)
Choice: 1
Living Room Light turned ON.
```

## Saved data

Settings are written to `smart_home_data.txt` in the folder the program is run from. Each line has this format:

```
id|type|name|isOn|extra
```

Example:

```
1|Light|Living Room Light|1|40
2|Fan|Bedroom Fan|1|5
3|Thermostat|Main Thermostat|1|27.5
4|SecuritySystem|Front Door Security|0|0
```

The last value (`extra`) is the brightness, speed, temperature, or the alarm flag (`1` = triggered). If the file is missing, the program starts with the default values. Lines that do not match a known device are skipped, and a value that cannot be read keeps its default.

## Notes

- The alarm can only be triggered while the security system is armed. Disarming it also resets the alarm.
- Settings are only saved when you choose option 3 or option 0, so use "Save and Exit" to keep your changes.
- The four devices are created in `SmartHomeController.cpp`. To add another device, create a new class that inherits from `Device` and register it there.

## Ideas for improvement

- Add and remove devices from the menu
- Schedules and timers (for example, turn the light on at 7 PM)
- Automation rules (for example, arm the security system when all lights are off)
- A simple GUI instead of the console menu

## Author

Kori Sachin Kumar
