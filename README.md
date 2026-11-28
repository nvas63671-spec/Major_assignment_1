# Major_assignment_1
The work and included requirements for the GitHub have been submitted here:
Utility Bill Calculator

Console-based C++ program for the Orange Walk BEL Agency. It asks for an account number, customer name, previous reading and current reading, validates the input, calculates tiered charges and the municipal surcharge, and prints an itemized invoice.

Rates
Item	Value
Base service fee	$18.50
Tier 1	$0.08 per kWh, first 500 kWh
Tier 2	$0.12 per kWh, next 500 kWh
Tier 3	$0.16 per kWh, above 1,000 kWh
Municipal Clean Energy Tax	5.5% of the consumption subtotal (base fee excluded)
Input Validation
Account number and name cannot be empty.
Readings must be numbers (letters or mixed text are rejected).
Readings cannot be negative.
The current reading cannot be less than the previous reading.
The program asks again until the input is valid.
Compile and Run
g++ -o bill src/main.cpp
./bill

On Windows (MinGW in Visual Studio Code):

g++ -o bill.exe src/main.cpp
bill.exe
Test Results
Test ID	Previous	Current	Units	T1	T2	T3	Subtotal	Tax	Total Due	Result
TC-01	1000.00	1000.00	0.00	$0.00	$0.00	$0.00	$0.00	$0.00	$18.50	Pass
TC-02	500.00	850.00	350.00	$28.00	$0.00	$0.00	$28.00	$1.54	$48.04	Pass
TC-03	1200.00	1950.00	750.00	$40.00	$30.00	$0.00	$70.00	$3.85	$92.35	Pass
TC-04	2000.00	3500.00	1500.00	$40.00	$60.00	$80.00	$180.00	$9.90	$208.40	Pass
TC-05	-50.00 then 1000.00	900.00 then 1100.00	100.00	$8.00	$0.00	$0.00	$8.00	$0.44	$26.94	Pass

TC-05: the negative previous reading (-50.00) was rejected, then 1000.00 was accepted. The current reading 900.00 was rejected because it is below the previous reading, then 1100.00 was accepted.

Sample run (ACC-9482, 1420.00 to 2670.50) gives a total due of $166.28, matching the assignment sample.
