1. IR Sensor Connections
Each IR sensor has three pins: VCC, GND, and OUT. Connect VCC to the Arduino 5V pin, GND to Arduino GND,
and OUT to the assigned digital input pin.
Sensor Arduino Digital Pin Purpose
Entry IR Sensor D2 Detects a vehicle at the entrance
Exit IR Sensor D3 Detects a vehicle at the exit
Parking Slot 1 D4 Detects occupancy of slot 1
Parking Slot 2 D5 Detects occupancy of slot 2
Parking Slot 3 D6 Detects occupancy of slot 3
Parking Slot 4 D7 Detects occupancy of slot 4
Sensor logic in the current code: LOW means an object/car is detected; HIGH means no object is detected. The code uses
INPUT_PULLUP for the sensor inputs.
2. Servo Motor and Power Supply
A typical servo has three wires: Red = positive supply, Brown/Black = GND, and Orange/Yellow = control signal.
Connect the signal wire to the Arduino pin specified in the servo code. Power the servo from a suitable regulated
supply (commonly 5V, according to the servo rating), not directly from the 12V adapter.
If using a 12V adapter with a buck converter: connect the adapter to the converter input, adjust and verify the
converter output with a multimeter before connecting the servo, then connect the regulated positive output to servo
positive and converter GND to servo GND. Connect Arduino GND to the same common GND. Do not connect 12V to
the servo.
Important: The exact servo signal pin and gate behavior must match the uploaded Arduino code. The sensor pin list above is from
the current Arduino code discussed (D2–D7); do not guess a servo pin.
3. Upload and Run the System
1. Connect the Arduino to the computer using a USB data cable.
2. Open the Arduino sketch in Arduino IDE, select the correct board and COM port, then click Upload.
3. Close the Arduino Serial Monitor before starting the Python application (the COM port should not be used by two
programs at once).
4. Open the Python project and check that its serial settings match the Arduino connection. The discussed Python
example uses COM12 and 9600 baud; change COM12 if Windows assigns a different port.
5. Run the Python application. The GUI receives Arduino messages and records vehicle entry/exit data in the SQLite
database file parking.db.
4. How the System Works
• The entry sensor detects a vehicle and the Arduino sends an entry event to the computer.
• The Python application records the vehicle code and entry time in SQLite.
• The four slot sensors detect whether each parking space is occupied or available.
• The exit sensor detects a vehicle leaving; the application records the exit time and updates its database.
5. Quick Checks• Confirm every sensor has the correct VCC, GND, and OUT connection.
• Make sure Arduino and sensor grounds are connected together.
• Verify the COM port and baud rate before running Python.
• Test each sensor separately before testing the complete system.
• Check the buck converter output with a multimeter before connecting the servo
