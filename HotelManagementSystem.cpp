#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
#include<cstdlib>
using namespace std;

// ---------------------------------------------------------
// CSV Helper Functions
// These let us save data as .csv files (which open directly
// in Excel / Google Sheets) instead of plain .txt files.
// ---------------------------------------------------------

// Removes commas from a piece of text so it never breaks a CSV column.
// (Mainly needed for free-text fields like Address, which often contain commas.)
string removeCommas(string text){
	string result = "";
	for(int i = 0; i < (int)text.length(); i++){
		if(text[i] != ',')
			result += text[i];
	}
	return result;
}

// Splits one line of CSV text into separate fields, using comma as the divider.
// Example: "12,John,0300-1234567" becomes fields[0]="12", fields[1]="John", fields[2]="0300-1234567"
void splitCSVLine(string line, string fields[], int &fieldCount){
	fieldCount = 0;
	string current = "";
	for(int i = 0; i < (int)line.length(); i++){
		if(line[i] == ','){
			fields[fieldCount] = current;
			fieldCount++;
			current = "";
		}
		else{
			current += line[i];
		}
	}
	fields[fieldCount] = current;
	fieldCount++;
}

class Person{
	protected:
		string name;
		string phoneNumber;
	public:
		virtual void display() = 0;
};
class User : public Person{
	private:
    	int userID;
    	string username;
    	string password;
    	string role; // Admin or Receptionist
	public:
		void setUser(int id, string n, string ph, string user, string pass, string r){
			userID = id;
			name = n;
			phoneNumber = ph;
			username = user;
			password = pass;
			role = r;
		}
		string getUsername(){
			return username;
		}
		string getPassword(){
			return password;
		}
		string getRole(){
			return role;
		}
    	void display(){
    		cout<<"User ID: "<<userID<<endl;
    		cout<<"Name: "<<name<<endl;
    		cout<<"Username: "<<username<<endl;
    		cout<<"Role: "<<role<<endl;
		}
};

class Customer : public Person{
	private:
    	int customerID;
    	string cnic;
    	string address;
	public:
		int getCustomerID(){
			return customerID;
		}
		void setCustomerID(int id){
			customerID = id;
		}
		void setName(string n){
			name = n;
		}
		void setPhone(string p){
			phoneNumber = p;
		}
		void setCNIC(string c){
			cnic = c;
		}
		void setAddress(string a){
			address = a;
		}
    	void addCustomer(Customer customers[], int totalCustomers){
    		bool duplicate;
    		do{
    			duplicate = false;
    			cout<<"\nEnter Customer ID: ";
    			cin>>customerID;
    			for(int i = 0; i < totalCustomers; i++){
    				if(customers[i].getCustomerID() == customerID){
    					duplicate = true;
    					cout<<"Customer ID already exists, try again!"<<endl;
    					break;
					}
				}
			} while(duplicate == true);
    		cin.ignore();
    		bool validName;
    		do{
    			validName = true;
    			cout<<"Enter customer name: ";
    			getline(cin, name);
    			for(int i = 0; i < name.length(); i++)
    			{
    				if(name[i] >= '0' && name[i] <= '9')
    				{
    					cout<<"Name cannot contain numbers. Try again!"<<endl;
    					validName = false;
    					break;
					}
				}
			} while(validName == false);
			bool validPhone;
			do{
				validPhone = true;
				cout<<"Enter phone number: ";
    			getline(cin, phoneNumber);
    			for(int i = 0; i < phoneNumber.length(); i++){
    				if(phoneNumber[i] < '0' || phoneNumber[i] > '9')
    				{
    					validPhone = false;
    					break;
					}
				}
				if(validPhone == false){
					cout<<"Phone number cannot contain alphabets, try again!"<<endl;
				}
			} while(validPhone == false);
			cin.ignore();
			bool validCnic;
			do{
				validCnic = true;
				cout<<"Enter CNIC: ";
    			getline(cin, cnic);
    			for(int i = 0; i < cnic.length(); i++){
    				if((cnic[i] < '0' || cnic[i] > '9') && cnic[i] != '-')
    				{
    					validCnic = false;
    					break;
					}
				}
				if(validCnic == false){
					cout<<"CNIC can only contain numbers and dashes, try again!"<<endl;
				}
			} while(validCnic == false);
    		cout<<"Enter Customer address: ";
    		getline(cin, address);
    		address = removeCommas(address); // commas would break the CSV file format
    		cout<<"Customer added Successfully!"<<endl;
		}
    	void updateCustomer(){
    		cin.ignore();
    		cout<<"Enter updated phone number: ";
    		getline(cin, phoneNumber);
    		cout<<"Enter updated address: ";
    		getline(cin, address);
    		address = removeCommas(address); // commas would break the CSV file format
    		cout<<"Customer updated successfully!"<<endl;
		}
		static void searchCustomer(Customer customers[], int totalCustomers){
			int id;
			bool found = false;
			cout<<"Enter customer ID to search: ";
			cin>>id;
			for(int i = 0; i < totalCustomers; i++)
			{
				if(customers[i].customerID == id)
				{
					customers[i].display();
					found = true;
					break;
				}
			}
			if(found == false)
			{
				cout<<"Customer not found!"<<endl;
			}
		}
		static void deleteCustomer(Customer customers[], int &totalCustomers){
			int id;
			bool found = false;
			cout<<"Enter customer ID to delete: ";
			cin>>id;
			for(int i = 0; i < totalCustomers; i++)
			{
				if(customers[i].getCustomerID() == id)
				{
					found = true;
					for(int j = i; j < totalCustomers - 1; j++)
					{
						customers[j] = customers[j+1];
					}
					totalCustomers--;
					cout<<"Customer deleted successfully!"<<endl;
					break;
				}
			}
			if(found == false)
			{
				cout<<"Customer not found!"<<endl;
			}
		}
    	void display(){
    		cout<<"---------------------------------"<<endl;
    		cout<<"Customer ID: "<<customerID<<endl;
    		cout<<"Customer name: "<<name<<endl;
    		cout<<"Phone number: "<<phoneNumber<<endl;
    		cout<<"Customer CNIC: "<<cnic<<endl;
    		cout<<"Customer address: "<<address<<endl;
		}
		void saveCustomer(){
			ifstream check("Hotel Customers.csv");
			bool fileExists = check.good();
			check.close();
			ofstream file("Hotel Customers.csv", ios::app);
			if(!fileExists){
				file<<"CustomerID,Name,PhoneNumber,CNIC,Address"<<endl;
			}
			file<<customerID<<","<<name<<","<<phoneNumber<<","<<cnic<<","<<address<<endl;
			file.close();
		}
		void writeCustomersToFile(ofstream &file){
			file<<customerID<<","<<name<<","<<phoneNumber<<","<<cnic<<","<<address<<endl;
		}
		~Customer(){
		}
};

class Room{
	private:
    	int roomID;
    	string roomType;      // Standard, Deluxe, Suite
    	double roomPrice;
    	string roomStatus;    // Available, Booked, Occupied
    	int roomCapacity;
	public:
		int getRoomID(){
			return roomID;
		}
		double getRoomPrice(){
			return roomPrice;
		}
		string getRoomStatus(){
			return roomStatus;
		}
		void setRoomStatus(string status){
			roomStatus = status;
		}
		void setRoomID(int id){
			roomID = id;
		}
		void setRoomType(string t){
			roomType = t;
		}
		void setRoomPrice(double p){
			roomPrice = p;
		}
		void setRoomCapacity(int c){
			roomCapacity = c;
		}
    	void addRoom(Room rooms[], int totalRooms){
    		bool duplicate;
    		do{
    			duplicate = false;
    			cout<<"Enter room number: ";
    			cin>>roomID;
    			for(int i = 0; i < totalRooms; i++){
    				if(rooms[i].getRoomID() == roomID){
    					duplicate = true;
    					cout<<"Room number already exists, try again!"<<endl;
    					break;
					}
				}
			} while(duplicate == true);
    		cin.ignore();
    		cout<<"Enter room type(Standard/Deluxe/Suite): ";
    		getline(cin, roomType);
    		cout<<"Enter room price: ";
    		cin>>roomPrice;
    		cout<<"Enter room capacity: ";
    		cin>>roomCapacity;
    		roomStatus = "Available";
    		cout<<"Room added successfully!"<<endl;
		}
    	void updateRoom(){
    		cin.ignore();
    		cout<<"Enter updated room type: ";
    		getline(cin, roomType);
    		cout<<"Enter updated room price: ";
    		cin>>roomPrice;
    		cout<<"Enter updated room capacity: ";
    		cin>>roomCapacity;
    		cout<<"Room updated successfully!"<<endl;
		}
    	static void deleteRoom(Room rooms[], int &totalRooms){
    		int id;
    		bool found = false;
    		cout<<"Enter Room number to delete: ";
    		cin>>id;
    		for(int i = 0; i < totalRooms; i++)
    		{
    			if(rooms[i].getRoomID() == id)
    			{
    				found = true;
    				for(int j = i; j < totalRooms - 1; j++)
    				{
    					rooms[j] = rooms[j+1];
					}
					totalRooms--;
					cout<<"Room deleted successfully!"<<endl;
					break;
				}
			}
			if(found == false)
			{
				cout<<"Room not found!"<<endl;
			}
		}
    	static void searchRoom(Room rooms[], int totalRooms){
    		int id;
    		bool found = false;
    		cout<<"Enter Room number to search: ";
    		cin>>id;
    		for(int i = 0; i < totalRooms; i++)
    		{
    			if(rooms[i].getRoomID() == id)
    			{
    				rooms[i].displayRoom();
    				found = true;
    				break;
				}
			}
			if(found == false)
			{
				cout<<"Room not found!"<<endl;
			}
		}
    	void displayRoom(){
    		cout<<"---------------------------------"<<endl;
    		cout<<"Room Number: "<<roomID<<endl;
    		cout<<"Room Type: "<<roomType<<endl;
    		cout<<"Room Price: "<<roomPrice<<endl;
    		cout<<"Room Capacity: "<<roomCapacity<<endl;
    		cout<<"Room Status: "<<roomStatus<<endl;
    		cout<<"---------------------------------"<<endl;
		}
    	void checkAvailability(){
    		if(roomStatus == "Available")
    		{
    			cout<<"Room is available!"<<endl;
			}
			if(roomStatus == "Booked")
			{
				cout<<"Room is already booked!"<<endl;
			}
			if(roomStatus == "Occupied")
			{
				cout<<"Room is currently occupied."<<endl;
			}
			if(roomStatus == "Maintenance")
			{
				cout<<"Room under maintenance!"<<endl;
			}
		}
		void saveRoom(){
			ifstream check("Hotel Rooms.csv");
			bool fileExists = check.good();
			check.close();
			ofstream file("Hotel Rooms.csv", ios::app);
			if(!fileExists){
				file<<"RoomID,RoomType,RoomPrice,RoomStatus,RoomCapacity"<<endl;
			}
			file<<roomID<<","<<roomType<<","<<roomPrice<<","<<roomStatus<<","<<roomCapacity<<endl;
			file.close();
		}
		void writeRoomToFile(ofstream &file)
		{
			file<<roomID<<","<<roomType<<","<<roomPrice<<","<<roomStatus<<","<<roomCapacity<<endl;
		}
		~Room(){
		}
};

class Booking{
	private:
    	int bookingID;
    	int customerID;
    	int roomID;
    	
		string bookingDate;
    	int checkInDay = 0;
    	int checkInMonth = 0;
    	int checkInYear = 0;
    	
    	int checkOutDay = 0;
    	int checkOutMonth = 0;
    	int checkOutYear = 0;
		
		int totalDays = 0;
    	string bookingStatus;
    	
    	double foodCharges = 0;

	public:
		int getRoomID(){
			return roomID;
		}
		int getCustomerID(){
			return customerID;
		}
		int getTotalDays(){
			return totalDays;
		}
		int getBookingID(){
			return bookingID;
		}
		string getBookingStatus(){
			return bookingStatus;
		}
		double getFoodCharges(){
			return foodCharges;
		}
		void setBookingID(int id){
			bookingID = id;
		}
		void setCustomerID(int id){ 
			customerID = id;
		}
		void setRoomID(int id){
			roomID = id;
		}
		void setBookingDate(string d){
			bookingDate = d;
		}
		void setFoodCharges(double f){
			foodCharges = f;
		}
		void setCheckIn(int d, int m, int y){ 
			checkInDay = d;
			checkInMonth = m;
			checkInYear = y;
		}
		void setCheckOut(int d, int m, int y){
			checkOutDay = d;
			checkOutMonth = m;
			checkOutYear = y;
		}
		void setBookingStatus(string s){
			bookingStatus = s;
		}
		void setTotalDays(int d){
			totalDays = d;
		}
		void addFoodCharges(double charges){
			foodCharges += charges;
		}
		int calculateDays(){
			int inTotalDays;
			int outTotalDays;
			inTotalDays = (checkInYear * 365) + (checkInMonth * 30) + checkInDay;
			outTotalDays = (checkOutYear * 365) + (checkOutMonth * 30) + checkOutDay;
			int days = outTotalDays - inTotalDays;
			if(days <= 0)
			{
				cout<<"Invalid dates!"<<endl;
				return 0;
			}
			return days;
		}
    	void createBooking(Room rooms[], int totalRooms, Booking bookings[], int totalBookings) {
    		bool duplicate;
    		do{
    			duplicate = false;
    			cout << "Enter booking ID: ";
    			cin >> bookingID;
    			for(int i = 0; i < totalBookings; i++){
    				if(bookings[i].getBookingID() == bookingID){
    					duplicate = true;
    					cout<<"Booking ID already exists, try again!"<<endl;
    					break;
					}
				}
			} while(duplicate == true);
    		cout << "Enter customer ID: ";
    		cin >> customerID;
    		cout << "Enter room ID: ";
    		cin >> roomID;
    
    		// Verify room exists and is available
    		bool roomFound = false;
    		for(int i = 0; i < totalRooms; i++){
        		if(rooms[i].getRoomID() == roomID){
            		roomFound = true;
            		if(rooms[i].getRoomStatus() != "Available"){
                		cout<<"Room is not available!"<<endl;
                		roomID = -1; // mark as failed
                		return;
            		}
            		break;
        		}
    		}
    		if(!roomFound){
        		cout<<"Room not found!"<<endl;
        		roomID = -1;
        		return;
    		}
    		cin.ignore();
    		cout<<"Enter booking date: ";
    		getline(cin, bookingDate);
    		bookingStatus = "Booked";
    		cout<<"Booking created successfully!"<<endl;
		}
    	void cancelBooking(){
    		bookingStatus = "Cancelled";
    		cout<<"Booking cancelled successfully!"<<endl;
		}
    	void checkIn(Room &r){
    		if(bookingStatus != "Booked"){
    			cout<<"Cannot Check-In! Booking status is: "<<bookingStatus<<endl;
    			return;
			}
    		cout<<"Enter check-In Date(DD MM YYYY): ";
    		cin>>checkInDay>>checkInMonth>>checkInYear;
    		cin.ignore();
    		bookingStatus = "Occupied";
    		r.setRoomStatus("Occupied");
    		cout<<"Customer Checked-In successfully!"<<endl;
		}
    	void checkOut(Room &r){
    		if(bookingStatus != "Occupied"){
    			cout<<"Cannot check-out! Customer is not checked-in."<<endl;
    			return;
			}
    		cout<<"Enter Check-Out Date(DD MM YYYY): ";
    		cin>>checkOutDay>>checkOutMonth>>checkOutYear;
    		cin.ignore();
    		totalDays = calculateDays();
    		if(totalDays == 0)
    		{
    			return;
			}
    		bookingStatus = "Completed";
    		r.setRoomStatus("Available");
    		cout<<"Customer checked-out successfully!"<<endl;
    		cout<<"Total Days stayed: "<<totalDays<<endl;
		}
    	void displayBooking(){
    		cout<<"---------------------------------"<<endl;
    		cout<<"Booking ID: "<<bookingID<<endl;
    		cout<<"Customer ID: "<<customerID<<endl;
    		cout<<"Room Number: "<<roomID<<endl;
    		cout<<"Booking Date: "<<bookingDate<<endl;
    		cout<<"Check-In Date: ";
    		if(checkInYear != 0)
    		{
    			cout<<checkInDay<<"/"<<checkInMonth<<"/"<<checkInYear<<endl;
			}
			else{
				cout<<"Not checked-in yet!"<<endl;
			}
    		cout<<"Check-Out Date: ";
    		if(checkOutYear != 0)
    		{
    			cout<<checkOutDay<<"/"<<checkOutMonth<<"/"<<checkOutYear<<endl;
			}
			else
			{
				cout<<"Not checked-out yet!"<<endl;
			}
    		cout<<"Total days: "<<totalDays<<endl;
    		cout<<"Booking Status: "<<bookingStatus<<endl;
		}
		void saveBooking(){
			ifstream check("Hotel Bookings.csv");
			bool fileExists = check.good();
			check.close();
			ofstream file("Hotel Bookings.csv", ios::app);
			if(!fileExists){
				file<<"BookingID,CustomerID,RoomID,BookingDate,CheckInDay,CheckInMonth,CheckInYear,CheckOutDay,CheckOutMonth,CheckOutYear,BookingStatus,TotalDays,FoodCharges"<<endl;
			}
			file<<bookingID<<","<<customerID<<","<<roomID<<","<<bookingDate<<","
				<<checkInDay<<","<<checkInMonth<<","<<checkInYear<<","
				<<checkOutDay<<","<<checkOutMonth<<","<<checkOutYear<<","
				<<bookingStatus<<","<<totalDays<<","<<foodCharges<<endl;
			file.close();
		}
		void writeBookingToFile(ofstream &file){
			file<<bookingID<<","<<customerID<<","<<roomID<<","<<bookingDate<<","
				<<checkInDay<<","<<checkInMonth<<","<<checkInYear<<","
				<<checkOutDay<<","<<checkOutMonth<<","<<checkOutYear<<","
				<<bookingStatus<<","<<totalDays<<","<<foodCharges<<endl;
		}
		~Booking(){
		}
};

class Bill{
	private:
    	int billID;
    	int customerID;
    	int roomID;
    	int bookingID;

    	double roomCharges;
    	double foodCharges;
    	double taxAmount;
    	double totalBill;

	public:
		void setBillData(int bId, int cId, int rId, int bkId){
			billID = bId;
			customerID = cId;
			roomID = rId;
			bookingID = bkId;
			roomCharges = 0;
			foodCharges = 0;
			taxAmount = 0;
			totalBill = 0;
		}
		int getRoomID(){
			return roomID;
		}
		int getCustomerID(){
			return customerID;
		}
		int getBookingID(){
			return bookingID;
		}
    	void calculateRoomBill(double roomPrice, int totalDays){
    		roomCharges = roomPrice * totalDays;
		}
    	void addFoodCharges(double charges){
    		foodCharges += charges;
		}
    	void generateFinalBill(){
    		// Tax: 10% on room charges, 5% on food charges (0 if no food ordered)
    		taxAmount = (roomCharges * 0.10) + (foodCharges * 0.05);
    		totalBill = roomCharges + foodCharges + taxAmount;
		}
    	void displayBill(){
    		cout<<"\n--------Final Bill--------"<<endl;
    		cout<<"Customer ID: "<<customerID<<endl;
    		cout<<"Room ID: "<<roomID<<endl;
    		cout<<fixed<<setprecision(2);
    		cout<<"Room Charges: "<<roomCharges<<endl;
    		cout<<"Food Charges: "<<foodCharges<<endl;
    		cout<<"Tax Amount: "<<taxAmount<<endl;
    		cout<<"------------------------------"<<endl;
    		cout<<"Total Bill: "<<totalBill<<endl;
		}
		void saveBill(){
			ifstream check("Hotel Bills.csv");
			bool fileExists = check.good();
			check.close();
			ofstream file("Hotel Bills.csv", ios::app);
			if(!fileExists){
				file<<"BillID,CustomerID,RoomID,BookingID,RoomCharges,FoodCharges,TaxAmount,TotalBill"<<endl;
			}
			file<<billID<<","<<customerID<<","<<roomID<<","<<bookingID<<","
				<<roomCharges<<","<<foodCharges<<","<<taxAmount<<","<<totalBill<<endl;
			file.close();
		}
		~Bill(){
		}
};

class Hotel{
	private:
		// Arrays for System Data
    	User users[50];
    	Room rooms[100];
    	Customer customers[100];
    	Booking bookings[100];
    	Bill bills[100];

    	// Restaurant Menu Arrays
    	string foodItems[20];
    	double foodPrices[20];

    	// Counters
    	int totalUsers;
    	int totalRooms;
    	int totalCustomers;
    	int totalBookings;
    	int totalBills;
    	int totalFoodItems;
    	
    	//current logged-in role
    	string currentRole;
    	
	public:
		Hotel(){
			totalUsers = 3;
			totalRooms = 0;
			totalCustomers = 0;
			totalBookings = 0;
			totalBills = 0;
			totalFoodItems = 5;
			users[0].setUser(1, "Hotel Admin", "0300-0000000", "admin", "admin123", "Admin");
			users[1].setUser(2, "Receptionist One", "0300-1111111", "receptionist1", "recep123", "Receptionist");
			users[2].setUser(3, "Receptionist Two", "0300-2222222", "receptionist2", "recep456", "Receptionist");
			foodItems[0] = "Burger";      foodPrices[0] = 500;
			foodItems[1] = "Pizza";       foodPrices[1] = 1200;
			foodItems[2] = "Tea";         foodPrices[2] = 100;
			foodItems[3] = "Biryani";     foodPrices[3] = 380;
			foodItems[4] = "Cold Drink";  foodPrices[4] = 120;
			loadRooms();
			loadCustomers();
			loadBookings();
		}
		bool login(){
			string username;
			string password;
			cout<<"------HOTEL LOGIN------"<<endl;
			cout<<"Enter username: ";
			cin>>username;
			cout<<"Enter password: ";
			cin>>password;
			for(int i = 0; i < totalUsers; i++){
				if(users[i].getUsername() == username && users[i].getPassword() == password){
					currentRole = users[i].getRole();
					cout<<"Login successful!"<<endl;
					cout<<"Logged In as: "<<currentRole<<endl;
					return true;
				}
			}
			cout<<"Invalid username or password. Try Again!"<<endl;
			return false;
		}
		void logout(){
			currentRole = "";
			cout<<"Logged Out successfully!"<<endl;
		}
    	void mainMenu(){
    		int choice;
    		while(true)
    		{
    			system("cls");
    			if(login() == false)
    			{
    				system("pause");
    				continue;
				}
				//Admin Menu
				if(currentRole == "Admin")
				{
					do{
						system("cls");
						cout<<"-----Admin Menu-----"<<endl;
						cout<<"1- Manage Rooms"<<endl;
						cout<<"2- Manage Customers"<<endl;
						cout<<"3- Manage Bookings"<<endl;
						cout<<"4- Restaurant Menu"<<endl;
						cout<<"5- Generate Bill"<<endl;
						cout<<"6- Generate Reports"<<endl;
						cout<<"7- LogOut"<<endl;
						cout<<"Enter Choice: ";
						cin>>choice;
						
						switch(choice)
						{
							case 1:
								manageRooms();
								break;
							case 2:
								manageCustomers();
								break;
							case 3:
								manageBookings();
								break;
							case 4:
								showRestaurantMenu();
								break;
							case 5:
								generateBill();
								break;
							case 6:
								generateReports();
								break;
							case 7:
								logout();
								break;
							default:
								cout<<"Invalid Choice!"<<endl;
						}
						system("pause");
					}
					while(choice != 7);
				}
				//Receptionist Menu
				else if(currentRole == "Receptionist")
				{
					do{
						system("cls");
						cout<<"-----Recetionist Menu-----"<<endl;
						cout<<"1- Manage Customers"<<endl;
						cout<<"2- Manage Bookings"<<endl;
						cout<<"3- Restaurant Menu"<<endl;
						cout<<"4- Generate Bill"<<endl;
						cout<<"5- LogOut"<<endl;
						cout<<"Enter Choice: ";
						cin>>choice;
						
						switch(choice)
						{
							case 1:
								manageCustomers();
								break;
							case 2:
								manageBookings();
								break;
							case 3:
								showRestaurantMenu();
								break;
							case 4:
								generateBill();
								break;
							case 5:
								logout();
								break;
							default:
								cout<<"Invalid Choice!"<<endl;
						}
						system("pause");
					}
					while(choice != 5);
				}
			}
		}

    	// Room Management
    	void manageRooms(){
    		int choice;
    		do{
    			system("cls");
    			cout<<"------ROOM MANAGEMENT------"<<endl;
    			cout<<"1- Add Room"<<endl;
    			cout<<"2- View All Rooms"<<endl;
    			cout<<"3- Update Rooms"<<endl;
    			cout<<"4- Check Room Availability"<<endl;
    			cout<<"5- Delete Room"<<endl;
    			cout<<"6- Search Room"<<endl;
    			cout<<"7- Back"<<endl;
    			cout<<"Enter choice: ";
    			cin>>choice;
    			
    			switch(choice)
    			{
    				case 1:
    					{
    						rooms[totalRooms].addRoom(rooms, totalRooms);
							rooms[totalRooms].saveRoom();
    						totalRooms++;
    						break;
    					}
    				case 2:
    					if(totalRooms == 0)
    					{
    						cout<<"No rooms found!"<<endl;
						}
						else
						{
							for(int i = 0; i < totalRooms; i++){
								rooms[i].displayRoom();
							}
						}
						break;
					case 3:
						int roomID;
						bool found;
						found = false;
						cout<<"Enter Room number to update: ";
						cin>>roomID;
						for(int i = 0; i < totalRooms; i++){
							if(rooms[i].getRoomID() == roomID)
							{
								rooms[i].updateRoom();
								rewriteRoomsFile();
								found = true;
								break;
							}
						}
						if(found == false)
						{
							cout<<"Room not found!"<<endl;
						}
						break;
					case 4:
						cout<<"Available Rooms: "<<endl;
						for(int i = 0; i < totalRooms; i++){
							if(rooms[i].getRoomStatus() == "Available")
							{
								rooms[i].displayRoom();
							}
						}
						break;
					case 5:
						rooms[0].deleteRoom(rooms, totalRooms);
						rewriteRoomsFile();
						break;
					case 6:
						rooms[0].searchRoom(rooms, totalRooms);
						break;
					case 7:
						break;
					default:
						cout<<"Invalid Choice!"<<endl;
				}
				system("pause");
			}
			while(choice != 7);
		}

    	// Customer Management
    	void manageCustomers(){
    		int choice;
    		do{
    			system("cls");
    			cout<<"------CUSTOMER MANAGEMENT------"<<endl;
    			cout<<"1- Add Customer"<<endl;
    			cout<<"2- View Customer"<<endl;
    			cout<<"3- Update Customer"<<endl;
    			cout<<"4- Search Customer"<<endl;
    			cout<<"5- DeleteCustomer"<<endl;
    			cout<<"6- Back"<<endl;
    			cout<<"Enter choice: ";
    			cin>>choice;
    			
    			switch(choice)
    			{
    				case 1:
    					{
    						customers[totalCustomers].addCustomer(customers, totalCustomers);
							customers[totalCustomers].saveCustomer();
    						totalCustomers++;
    						break;
    					}
    				case 2:
    					if(totalCustomers == 0)
    					{
    						cout<<"No customers found!"<<endl;
						}
						else
						{
							for(int i = 0; i < totalCustomers; i++)
							{
								customers[i].display();
							}
						}
						break;
					case 3:
						int customerID;
						bool found;
						found = false;
						cout<<"Enter Customer ID to update: ";
						cin>>customerID;
						for(int i = 0; i < totalCustomers; i++)
						{
							if(customers[i].getCustomerID() == customerID)
							{
								customers[i].updateCustomer();
								rewriteCustomersFile();
								found = true;
								break;
							}
						}
						if(found == false)
						{
							cout<<"Customer not found!"<<endl;
						}
						break;
					case 4:
						customers[0].searchCustomer(customers, totalCustomers);
						break;
					case 5:
						customers[0].deleteCustomer(customers, totalCustomers);
						rewriteCustomersFile();
						break;
					case 6:
						break;
					default:
						cout<<"Invalid choice!"<<endl;	
				}
				system("pause");
			}
			while(choice != 6);
		}

    	// Booking Management
    	void manageBookings(){
    		int choice;
    		do{
    			system("cls");
    			cout<<"------BOOKING MANAGEMENT------"<<endl;
    			cout<<"1- Create Booking"<<endl;
    			cout<<"2- View Bookings"<<endl;
    			cout<<"3- Check-In Customer"<<endl;
    			cout<<"4- Check-Out Customer"<<endl;
    			cout<<"5- Cancel Booking"<<endl;
    			cout<<"6- Back"<<endl;
    			cout<<"Enter choice:"<<endl;
    			cin>>choice;
    			
    			switch(choice)
    			{
    				case 1:
    					bookings[totalBookings].createBooking(rooms, totalRooms, bookings, totalBookings);
    					if(bookings[totalBookings].getRoomID() == -1)
    					{
    						break;
						}
    					for(int i = 0; i < totalRooms; i++)
    					{
    						if(rooms[i].getRoomID() == bookings[totalBookings].getRoomID())
    						{
    							rooms[i].setRoomStatus("Booked");
    							break;
							}
						}
    					bookings[totalBookings].saveBooking();
    					totalBookings++;
    					break;
    				case 2:
    					if(totalBookings == 0)
    					{
    						cout<<"No bookings found!"<<endl;
						}
						else
						{
							for(int i = 0; i < totalBookings; i++)
							{
								if(bookings[i].getBookingStatus() != "Cancelled")
								{
									bookings[i].displayBooking();
								}
							}
						}
						break;
					case 3:
					{
						int bookingIDin;
						bool found = false;
						cout<<"Enter Booking ID: ";
						cin>>bookingIDin;
						for(int i = 0; i < totalBookings; i++)
						{
							if(bookings[i].getBookingID() == bookingIDin)
							{
								for(int j = 0; j < totalRooms; j++){
									if(rooms[j].getRoomID() == bookings[i].getRoomID())
									{
										bookings[i].checkIn(rooms[j]);
										rewriteRoomsFile();
										rewriteBookingsFile();
										found = true;
										break;
									}
								}
								break;
							}
						}
						if(!found)
						{
							cout<<"Booking not found!"<<endl;
						}
						break;
					}
					case 4:
					{	
						bool found = false;
						int bookingIDout;
						cout<<"Enter Booking ID: ";
						cin>>bookingIDout;
						for(int i = 0; i < totalBookings; i++)
						{
							if(bookings[i].getBookingID() == bookingIDout)
							{
								for(int j = 0; j < totalRooms; j++)
								{
									if(rooms[j].getRoomID() == bookings[i].getRoomID())
									{
										bookings[i].checkOut(rooms[j]);
										rewriteRoomsFile();
										rewriteBookingsFile();
										found = true;
										break;
									}
								}
								break;
							}
						}
						if(!found)
						{
							cout<<"Booking not found!"<<endl;
						}
						break;
					}
					case 5:
					{
						bool found = false;
						int bookingID;
						cout<<"Enter booking ID: ";
						cin>>bookingID;
						for(int i = 0; i < totalBookings; i++)
						{
							if(bookings[i].getBookingID() == bookingID)
							{
								bookings[i].cancelBooking();
								for(int j = 0; j < totalRooms; j++)
								{
									if(rooms[j].getRoomID() == bookings[i].getRoomID())
									{
										rooms[j].setRoomStatus("Available");
										rewriteRoomsFile();
										rewriteBookingsFile();
										break;
									}
								}
								found = true;
								break;
							}
						}
						if(found == false)
						{
							cout<<"Booking not found!"<<endl;
						}
						break;
					}
					case 6:
						break;
					default:
						cout<<"Invalid choice!"<<endl;
				}
				system("pause");
			}
			while(choice != 6);
		}

    	// Restaurant Management
    	void showRestaurantMenu(){
    		system("cls");
    		cout<<"------RESTAURANT MENU------"<<endl;
    		for(int i = 0; i < totalFoodItems; i++)
    		{
    			cout<<i+1<<"- "<<foodItems[i]<<"---- Rs. "<<foodPrices[i]<<endl;
			}
			cout<<endl;
			takeFoodOrder();
		}
    	void takeFoodOrder(){
    		int choice;
    		int quantity;
    		int bookingID;
    		bool found = false;
    		int bookingIndex = -1;
    		cout<<"Enter Booking ID for food order: "<<endl;
    		cin>>bookingID;
    		for(int i = 0; i < totalBookings; i++){
    			if(bookings[i].getBookingID() == bookingID){
    				found = true;
    				bookingIndex = i;
    			}
    		}
    		if(found == false){
    			cout<<"Invalid booking ID!"<<endl;
    			return;
			}
			char again;
			do{
				cout<<"Enter food item number: ";
				cin>>choice;
				if(choice >= 1 && choice <= totalFoodItems){
					cout<<"Enter food quantity: ";
					cin>>quantity;
					if(quantity <= 0){
						cout<<"Invalid quantity!"<<endl;
					}
					else{
						bookings[bookingIndex].addFoodCharges(foodPrices[choice - 1]*quantity);
						cout<<"Item ordered successfully!"<<endl;
					}
				}
				else{
					cout<<"Invalid Item!"<<endl;
				}
				cout<<"Add more items(Y/N): ";
				cin>>again;
			}
			while(again == 'Y' || again == 'y');
			rewriteBookingsFile(); // save the updated food charges so they aren't lost on restart
		}

    	// Billing
    	void generateBill(){
    		int bookingID;
    		bool found = false;
    		cout<<"Enter booking ID: ";
    		cin>>bookingID;
    		for(int i = 0; i < totalBookings; i++){
    			if(bookings[i].getBookingID() == bookingID){
    				double roomPrice = 0;
    				int roomID = bookings[i].getRoomID();
    				int customerID = bookings[i].getCustomerID();
    				int days = bookings[i].getTotalDays();
    				if(days <= 0){
    					cout<<"Customer has not checked out yet!"<<endl;
    					return;
					}
    				for(int j = 0; j < totalRooms; j++){
    					if(rooms[j].getRoomID() == roomID){
    						roomPrice = rooms[j].getRoomPrice();
    						break;
						}
					}
					//to prevent duplicate billing
					bool alreadyBilled = false;
					for(int k = 0; k < totalBills; k++){
						if(bills[k].getBookingID() == bookingID){
							cout<<"Bill already generated for this booking."<<endl;
							alreadyBilled = true;
							break;
						}
					}
					if(alreadyBilled){
						break;
					}
					bills[totalBills].setBillData(totalBills + 1, bookings[i].getCustomerID(), roomID, bookingID);
					bills[totalBills].calculateRoomBill(roomPrice, bookings[i].getTotalDays());
					bills[totalBills].addFoodCharges(bookings[i].getFoodCharges());
					bills[totalBills].generateFinalBill();
					bills[totalBills].displayBill();
					bills[totalBills].saveBill();
					totalBills++;
					found = true;
					break;
				}
			}
			if(found == false){
				cout<<"Booking not found!"<<endl;
			}
		}

    	// Reports
    	void generateReports(){
    		system("cls");
    		cout<<"------HOTEL REPORTS------"<<endl;
    		cout<<"Total Rooms: "<<totalRooms<<endl;
    		int available = 0, booked = 0, occupied = 0;
    		for(int i = 0; i < totalRooms; i++){
    			if(rooms[i].getRoomStatus() == "Available")
    				available++;
    			else if(rooms[i].getRoomStatus() == "Booked")
    				booked++;
    			else if(rooms[i].getRoomStatus() == "Occupied")
    				occupied++;
			}
			cout<<"Available Rooms: "<<available<<endl;
			cout<<"Booked Rooms: "<<booked<<endl;
			cout<<"Occupied Rooms: "<<occupied<<endl;
    		cout<<"Total Customers: "<<totalCustomers<<endl;
    		cout<<"Total Bookings: "<<totalBookings<<endl;
    		cout<<"Total Bills Generated: "<<totalBills<<endl;
    		cout<<"------ROOM DETAILS------"<<endl;
    		for(int i = 0; i < totalRooms; i++)
    		{
    			rooms[i].displayRoom();
    			cout<<endl;
			}
			cout<<"------CUSTOMER DETAILS------"<<endl;
			Person* p;
			for(int i = 0; i < totalCustomers; i++)
			{
				p = &customers[i];
				p -> display();
				cout<<endl;
			}
			cout<<"------BOOKING DETAILS------"<<endl;
			for(int i = 0; i < totalBookings; i++)
			{
				if(bookings[i].getBookingStatus() != "Cancelled"){
					bookings[i].displayBooking();
					cout<<endl;
				}
			}
		}
		void rewriteRoomsFile(){
			ofstream file("Hotel Rooms.csv");
			file<<"RoomID,RoomType,RoomPrice,RoomStatus,RoomCapacity"<<endl;
			for(int i = 0; i < totalRooms; i++)
			{
				rooms[i].writeRoomToFile(file);
			}
			file.close();
		}
		void rewriteBookingsFile(){
    		ofstream file("Hotel Bookings.csv");
    		file<<"BookingID,CustomerID,RoomID,BookingDate,CheckInDay,CheckInMonth,CheckInYear,CheckOutDay,CheckOutMonth,CheckOutYear,BookingStatus,TotalDays,FoodCharges"<<endl;
    		for(int i = 0; i < totalBookings; i++){
        		bookings[i].writeBookingToFile(file);
    		}
    		file.close();
		}
		void rewriteCustomersFile(){
			ofstream file("Hotel Customers.csv");
			file<<"CustomerID,Name,PhoneNumber,CNIC,Address"<<endl;
			for(int i = 0; i < totalCustomers; i++){
				customers[i].writeCustomersToFile(file);
			}
			file.close();
		}
		void loadRooms(){
			ifstream file("Hotel Rooms.csv");
			if(!file)
				return;
			string line;
			getline(file, line); // skip header row
			string fields[10];
			int fieldCount;
			while(getline(file, line)){
				if(line.length() == 0)
					continue;
				splitCSVLine(line, fields, fieldCount);
				rooms[totalRooms].setRoomID(atoi(fields[0].c_str()));
				rooms[totalRooms].setRoomType(fields[1]);
				rooms[totalRooms].setRoomPrice(atof(fields[2].c_str()));
				rooms[totalRooms].setRoomStatus(fields[3]);
				rooms[totalRooms].setRoomCapacity(atoi(fields[4].c_str()));
				totalRooms++;
			}
			file.close();
		}
		void loadCustomers(){
			ifstream file("Hotel Customers.csv");
			if(!file)
				return;
			string line;
			getline(file, line); // skip header row
			string fields[10];
			int fieldCount;
			while(getline(file, line)){
				if(line.length() == 0)
					continue;
				splitCSVLine(line, fields, fieldCount);
				customers[totalCustomers].setCustomerID(atoi(fields[0].c_str()));
				customers[totalCustomers].setName(fields[1]);
				customers[totalCustomers].setPhone(fields[2]);
				customers[totalCustomers].setCNIC(fields[3]);
				customers[totalCustomers].setAddress(fields[4]);
				totalCustomers++;
			}
			file.close();
		}
		void loadBookings(){
    		ifstream file("Hotel Bookings.csv");
    		if (!file) return;
    		string line;
    		getline(file, line); // skip header row
    		string fields[20];
    		int fieldCount;
    		while(getline(file, line)){
    			if(line.length() == 0)
    				continue;
    			splitCSVLine(line, fields, fieldCount);
        		bookings[totalBookings].setBookingID(atoi(fields[0].c_str()));
        		bookings[totalBookings].setCustomerID(atoi(fields[1].c_str()));
        		bookings[totalBookings].setRoomID(atoi(fields[2].c_str()));
        		bookings[totalBookings].setBookingDate(fields[3]);
        		bookings[totalBookings].setCheckIn(atoi(fields[4].c_str()), atoi(fields[5].c_str()), atoi(fields[6].c_str()));
        		bookings[totalBookings].setCheckOut(atoi(fields[7].c_str()), atoi(fields[8].c_str()), atoi(fields[9].c_str()));
        		bookings[totalBookings].setBookingStatus(fields[10]);
        		bookings[totalBookings].setTotalDays(atoi(fields[11].c_str()));
        		bookings[totalBookings].setFoodCharges(atof(fields[12].c_str()));
        		totalBookings++;
    		}
    		file.close();
		}		
		~Hotel(){
			cout<<"System Closing!"<<endl;
		}
};

int main()
{
    Hotel h;
    h.mainMenu();

    return 0;
}
