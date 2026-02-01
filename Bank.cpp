#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include<Windows.h>
#include<math.h>
using namespace std;


struct Clyent {
	string Accountnumber;
	string pinCode;
	string name;
	string Phone;
	string Blance;
};
struct User {
	string Username;
	string Password;
};
enum Transaction
{
	Deposit = 1,
	Withdraw,
	TotalBalance,
	MainMenu
};
enum MngUser {
	Show = 1,
	Add,
	Deletee,
	Updatee,
	Findd,
	Clearr,
	Main_Menuee
};
void login();
User EntertoManage();
fstream DataUsers;
fstream DataCLYfile;
vector <string> fillVetor(string pathh) {
	vector <string> CLYE;
	string line;
	DataCLYfile.open(pathh, ios::in);
	if (DataCLYfile.is_open()) {
		while (getline(DataCLYfile, line))
		{
			CLYE.push_back(line);
		}
		DataCLYfile.close();
	}
	return CLYE;

}

void nl(int n, char c) {
	for (int i = 0; i < n; i++) {
		cout << c;
	}
	cout << endl;
}

void screen() {
	nl(50, '=');
	cout << "                \033[1;34mMain Menu Screen\033[0m\n";
	nl(50, '=');
	cout << "\t" << "=>1 < Show Client List.\n"
		<< "\t" << "=>2 < Add New Client.\n"
		<< "\t" << "=>3 < Delete Client.\n"
		<< "\t" << "=>4 < Update Client Info.\n"
		<< "\t" << "=>5 < Find Client.\n"
		<< "\t" << "=>6 < Clear All Clients.\n"
		<< "\t" << "=>7 < Transactions.\n"
		<< "\t" << "=>8 < Manage Users..\n"
		<< "\t" << "=>9 < Logout .\n"
		<< "\t" << "=>10< Exit." << endl;
	nl(50, '=');
	cout << "Choose What do you want do? ==> 1,2,....,10 <==: ";
}

vector<string> splitToVector(string Dataclyent, string delam = "||") {
	int pos;
	vector<string> c;

	while ((pos = Dataclyent.find(delam)) != string::npos) {
		c.push_back(Dataclyent.substr(0, pos));
		Dataclyent.erase(0, pos + delam.length());
	}

	c.push_back(Dataclyent);
	return c;
}

void display(vector <string >& Clyents) {

	cout << "                                             Client List (" << Clyents.size() << ") Client(s)\n";
	nl(105, '_');
	vector <string> c;
	cout << "\n| Account Number | Pin Code | Client Name                         | Phone            |Balance\n";
	nl(105, '_');
	cout << "\n                               Waiting Loading Data From File.... \n";
	Sleep(2000);
	system("cls");
	cout << "                                             Client List (" << Clyents.size() << ") Client(s)\n";
	nl(105, '_');
	cout << "\n| Account Number | Pin Code | Client Name                         | Phone            |Balance\n";
	nl(105, '_');
	for (string CLY : Clyents) {
		c = splitToVector(CLY);
		cout << "| " << left << setw(15) << c[0]
			<< "| " << left << setw(9) << c[1]
			<< "| " << left << setw(35) << c[2]
			<< "| " << left << setw(16) << c[3]
			<< "| " << left << setw(7) << c[4] << endl;


	}


	cout << "\nMain Menu  ";
	system("pause");

}
string joindataclyent(Clyent clyadd, string delam = "||") {
	string join = "";
	join += clyadd.Accountnumber + delam;
	join += clyadd.pinCode + delam;
	join += clyadd.name + delam;
	join += clyadd.Phone + delam;
	join += clyadd.Blance;
	return join;

}

bool uniqeAccountnumber(string checkk,string pathh) {
	string line;
	Clyent clientsearch;
	vector <string> c;
	cout << "\nCheck Accoount is Unique Or Not....\n ";
	Sleep(500);
	DataCLYfile.open(pathh, ios::in);
	if (DataCLYfile.is_open()) {
		while (getline(DataCLYfile, line))
		{
			c = splitToVector(line);

			if (c[0] == checkk) {
				DataCLYfile.close();
				return true;
			}
		}
		DataCLYfile.close();
	}
	return false;
}

Clyent Readclientdata() {
	Clyent clyaddd;
	cout << "Enter Account Number: ";
	getline(cin >> ws, clyaddd.Accountnumber);

	while (uniqeAccountnumber(clyaddd.Accountnumber, "Clyents_Data.txt")) {
		cout << "Client with [" << clyaddd.Accountnumber << "] already exists, Enter another Account Number: ";
		getline(cin >> ws, clyaddd.Accountnumber);
	}

	cout << "Enter PinCode: ";
	getline(cin, clyaddd.pinCode);
	cout << "Enter Name: ";
	getline(cin, clyaddd.name);
	cout << "Enter Phone: ";
	getline(cin, clyaddd.Phone);
	cout << "Enter Account Balance: ";
	getline(cin, clyaddd.Blance);
	return clyaddd;
}
void addClyent(vector <string > Clyents) {
	nl(50, '-');
	cout << "         Add New Clients Sccreen\n";
	nl(50, '-');
	cout << "Adding New Client:\n" << endl;
	Clyent clyadd = Readclientdata();
	DataCLYfile.open("Clyents_Data.txt", ios::out | ios::app);
	if (DataCLYfile.is_open()) {
		DataCLYfile << joindataclyent(clyadd) << endl;

	}
	DataCLYfile.close();


}

void Delete(vector<string>& Clyents) {

	nl(50, '.');
	cout << "         Delete Client Screen\n";
	nl(50, '.');

	string accnum;
	bool checkfound = false;

	cout << "Enter Account Number to Delete Client: ";
	cin >> accnum;


	for (string& CLY : Clyents) {

		vector<string> data = splitToVector(CLY);

		if (data[0] == accnum) {
			checkfound = true;

			cout << "The Following are the client Details : \n";
			nl(50, '-');
			cout << "Account Number => " << data[0] << endl;
			cout << "Pin Code       => " << data[1] << endl;
			cout << "Name           => " << data[2] << endl;
			cout << "Phone          => " << data[3] << endl;
			cout << "Balance        => " << data[4] << endl;
			nl(50, '-');

			char ans;
			cout << "Are you sure you want to delete this client? Y/N: ";
			cin >> ans;

			if (toupper(ans) == 'Y') {
				CLY = "";
				cout << "Deleting...........";
				Sleep(1000);
				cout << "\nClient with Account Number ==> " << accnum << " <== Deleted Sccussfuly\n";

			}
			else {
				cout << "\nMain Menu\n";
				system("pause");
				return;
			}
			break;
		}
	}

	if (!checkfound) {
		cout << "Client with Account Number ==> " << accnum << " <== Not Found\n";
		system("pause");
		return;
	}


	ofstream DataCLYfile("Clyents_Data.txt", ios::out);

	for (string CLY : Clyents) {
		if (!CLY.empty())
			DataCLYfile << CLY << endl;
	}

	DataCLYfile.close();
	system("pause");
}


void Update(vector<string>& Clyents) {

	nl(50, '.');
	cout << "         Update Client Screen\n";
	nl(50, '.');

	string accnum;
	bool checkfound = false;

	cout << "Enter Account Number to Update Client: ";
	cin >> accnum;


	for (string& CLY : Clyents) {

		vector<string> data = splitToVector(CLY);

		if (data[0] == accnum) {
			checkfound = true;

			cout << "The Following are the client Details : \n";
			nl(50, '-');
			cout << "Account Number => " << data[0] << endl;
			cout << "Pin Code       => " << data[1] << endl;
			cout << "Name           => " << data[2] << endl;
			cout << "Phone          => " << data[3] << endl;
			cout << "Balance        => " << data[4] << endl;
			nl(50, '-');

			char ans;
			cout << "Are you sure you want to Update this client? Y/N: ";
			cin >> ans;

			if (toupper(ans) == 'Y') {
				Clyent cc;
				cc.Accountnumber = accnum;
				cout << "Enter PinCode: ";
				getline(cin >> ws, cc.pinCode);
				cout << "Enter Name: ";
				getline(cin, cc.name);
				cout << "Enter Phone: ";
				getline(cin, cc.Phone);
				cout << "Enter Account Balance: ";
				getline(cin, cc.Blance);
				CLY = joindataclyent(cc);
				cout << "Updating...........";
				Sleep(1000);
				cout << "\nClient with Account Number ==> " << accnum << " <== Updated Sccussfuly\n";


			}
			else {
				cout << "Enter any key to go back to Main Menu...... ";
				system("pause>0");
				return;
			}
			break;
		}
	}

	if (!checkfound) {
		cout << "Client with Account Number ==> " << accnum << " <== Not Found\n";
		system("pause");
		return;
	}


	ofstream DataCLYfile("Clyents_Data.txt", ios::out);

	for (string CLY : Clyents) {
		if (!CLY.empty())
			DataCLYfile << CLY << endl;
	}

	DataCLYfile.close();
	system("pause");
}

void Find(vector<string>& Clyents) {
	nl(50, '.');
	cout << "         Find Client Screen\n";
	nl(50, '.');
	string accnum;
	bool checkfound = false;
	cout << "Enter Account Number to Find Client: ";
	cin >> accnum;


	for (string& CLY : Clyents) {

		vector<string> data = splitToVector(CLY);

		if (data[0] == accnum) {
			checkfound = true;

			cout << "The Following are the client Details : \n";
			nl(50, '-');
			cout << "Account Number => " << data[0] << endl;
			cout << "Pin Code       => " << data[1] << endl;
			cout << "Name           => " << data[2] << endl;
			cout << "Phone          => " << data[3] << endl;
			cout << "Balance        => " << data[4] << endl;
			nl(50, '-');
			cout << "Enter any key to go back to Main Menu...... ";
			system("pause>0");
		}
	}

	if (!checkfound) {
		cout << "Client with Account Number ==> " << accnum << " <== Not Found\n";
		system("pause");
		return;
	}
}
void clear(vector<string>& Clyents) {
	nl(50, '.');
	cout << "         Clear All Clients Screen\n";
	nl(50, '.');
	char ans;
	cout << "Are you sure you want to Clear All Clients? Y/N: ";
	cin >> ans;
	if (toupper(ans) == 'Y') {
		ofstream DataCLYfile("Clyents_Data.txt", ios::out);
		DataCLYfile.close();
		Clyents.clear();
		cout << "Clearing All Clients...........";
		Sleep(1000);
		cout << "\nAll Clients Cleared Sccussfuly\n";
	}
	else {
		cout << "Enter any key to go back to Main Menu...... ";
		system("pause>0");
		return;
	}
	cout << "\nMain Menu  ";
	system("pause");
}
void subscreen() {
	cout << "\t" << "=>1< Deposit.\n"
		<< "\t" << "=>2< Withdraw.\n"
		<< "\t" << "=>3< Total Balance.\n"
		<< "\t" << "=>4< Main Menu." << endl;

}

void deposit(vector<string>& Clyents) {
	nl(35, '_.');
	cout << "         Deposit Screen\n";
	nl(35, '_.');

	string accnum;
	cout << "\nPlease Enter account number to deposit : ";
	cin >> accnum;

	bool checkfound = false;

	for (string& CLY : Clyents) {

		vector<string> data = splitToVector(CLY);

		if (data[0] == accnum) {
			cout << "The Following are the client Details : \n";
			nl(50, '-');
			cout << "Account Number => " << data[0] << endl;
			cout << "Pin Code       => " << data[1] << endl;
			cout << "Name           => " << data[2] << endl;
			cout << "Phone          => " << data[3] << endl;
			cout << "Balance        => " << data[4] << endl;
			nl(50, '-');

			double amount;
			cout << "Enter amount to deposit: ";
			cin >> amount;

			if (amount <= 0) {
				cout << "Invalid amount!\n";
				system("pause");
				return;
			}

			cout << "Are you sure you want to deposit " << amount << " to this account? Y/N: ";
			char ans;
			cin >> ans;

			if (toupper(ans) == 'Y') {
				double currentBalance = stod(data[4]);
				currentBalance += amount;
				data[4] = to_string(currentBalance);
				Clyent cc;
				cc.Accountnumber = data[0];
				cc.pinCode = data[1];
				cc.name = data[2];
				cc.Phone = data[3];
				cc.Blance = data[4];
				CLY = joindataclyent(cc);
				checkfound = true;
				cout << "Depositing...........";
				Sleep(1000);
				break;
			}
			else {
				cout << "\nMain Menu\n";
				system("pause");
				return;
			}
		}
	}

	if (!checkfound) {
		cout << "Client with Account Number ==> " << accnum << " <== Not Found\n";
		system("pause");
		return;
	}

	DataCLYfile.open("Clyents_Data.txt", ios::out);

	for (string CLY : Clyents) {
		if (!CLY.empty())
			DataCLYfile << CLY << endl;
	}

	DataCLYfile.close();
	system("pause");
}


void withdraw(vector<string>& Clyents) {
	nl(35, '_.');
	cout << "         withdraw Screen\n";
	nl(35, '_.');

	string accnum;
	cout << "\nPlease Enter account number to withdraw : ";
	cin >> accnum;

	bool checkfound = false;

	for (string& CLY : Clyents) {

		vector<string> data = splitToVector(CLY);

		if (data[0] == accnum) {
			cout << "The Following are the client Details : \n";
			nl(50, '-');
			cout << "Account Number => " << data[0] << endl;
			cout << "Pin Code       => " << data[1] << endl;
			cout << "Name           => " << data[2] << endl;
			cout << "Phone          => " << data[3] << endl;
			cout << "Balance        => " << data[4] << endl;
			nl(50, '-');

			double amount;
			cout << "Enter amount to withdraw: ";
			cin >> amount;

			if (amount <= 0) {
				cout << "Invalid amount!\n";
				system("pause");
				return;
			}
			while (amount > stod(data[4])) {
				cout << "Insufficient balance! Your current balance is " << data[4] << ".\nPlease enter a valid amount to withdraw: ";
				cin >> amount;
			}

			cout << "Are you sure you want to Perform " << amount << " to this account? Y/N: ";
			char ans;
			cin >> ans;

			if (toupper(ans) == 'Y') {
				double currentBalance = stod(data[4]);
				currentBalance -= amount;
				data[4] = to_string(currentBalance);
				Clyent cc;
				cc.Accountnumber = data[0];
				cc.pinCode = data[1];
				cc.name = data[2];
				cc.Phone = data[3];
				cc.Blance = data[4];
				CLY = joindataclyent(cc);
				checkfound = true;
				cout << "Depositing...........";
				Sleep(1000);
				break;
			}
			else {
				cout << "\nMain Menu\n";
				system("pause");
				return;
			}
		}
	}

	if (!checkfound) {
		cout << "Client with Account Number ==> " << accnum << " <== Not Found\n";
		system("pause");
		return;
	}

	DataCLYfile.open("Clyents_Data.txt", ios::out);

	for (string CLY : Clyents) {
		if (!CLY.empty())
			DataCLYfile << CLY << endl;
	}

	DataCLYfile.close();
	system("pause");
}
void totalbalance(vector<string>& Clyents) {
	cout << "\n                           Calculating Total Balances.... \n";
	nl(75, '=');
	cout << "| Account Number | Client Name                         | Balance \n";
	nl(75, '=');
	double total = 0.0;

	Sleep(2000);
	for (string& CLY : Clyents) {
		vector<string> data = splitToVector(CLY);
		cout << "| " << left << setw(15) << data[0]
			<< "| " << left << setw(35) << data[2]
			<< "| " << left << setw(7) << data[4] << " \n";
		total += stod(data[4]);
	}
	nl(75, '=');
	cout << "\n                  Total Balance of All Clients is: " << total << "\n";
	cout << "\nMain Menu  ";
	system("pause");
}

void Transactions(vector<string>& Clyents) {


	string input;
	int choose;



	while (true) {
		system("cls");
		nl(35, '_.');
		cout << "         Transactions Screen\n";
		nl(35, '_.');
		subscreen();
		nl(35, '_.');
		cout << "\nChoose What do you want do? ==> 1,2,3,4 <==: ";
		cin >> input;

		try {
			choose = stoi(input);
		}
		catch (...) {
			cout << "Invalid input! Please enter a number.\n";
			system("pause");
			return;
		}

		Transaction choice = static_cast<Transaction>(choose);
		system("cls");
		switch (choose) {
		case Transaction::Deposit:
			deposit(Clyents);
			break;
		case Transaction::Withdraw:
			withdraw(Clyents);
			break;
		case Transaction::TotalBalance:
			totalbalance(Clyents);
			break;
		case Transaction::MainMenu:
			return;
			break;
		default:
			cout << "\nEnter Valid Choice\nMain Menu   ";
			system("pause");



		}
	}

}
void ScreenMngU() {
	nl(50, '.');
	cout << "\n              Manage users menue Screen\n";
	nl(50, '.');
	cout << "\t" << "=>1 < List User.\n"
		<< "\t" << "=>2 < Add New user.\n"
		<< "\t" << "=>3 < Delete User.\n"
		<< "\t" << "=>4 < Update User Info.\n"
		<< "\t" << "=>5 < Find User.\n"
		<< "\t" << "=>6 < Clear All User.\n"
		<< "\t" << "=>7 < Main Menue.\n";
	nl(50, '.');
	cout << "Choose what do you want to do? ==>1 to 7<==?";
}
void displayU(vector<string> Users) {


	if (Users.empty()) {
		cout << "No User ";
	}
	else {
		cout << "\n                               Waiting Loading Data From File.... \n";
		Sleep(1000);
		system("cls");
		vector<string> User;

		cout << "                            Users List (" << Users.size() << ") User(s) .\n";
		nl(100, '_');

		cout << "\n| User Name      | Password   | Permissions \n";
		nl(100, '_');
		cout << endl;

		for (string usr : Users) {
			User = splitToVector(usr);
			cout << "| " << left << setw(15) << User[0];
			cout << "| " << left << setw(11) << User[1];
			cout << "| " << left << setw(11) << User[2];
			cout << "\n\n";
		}

		cout << endl;
		nl(100, '_');
		cout << "\n\n\nPress any key to go back to Transactions Menue...";
		system("pause>0"); 
	}
}

User adduserdata() {
	User Ddusr;
	cout << "Enter Username? ";
	getline(cin >> ws, Ddusr.Username);
	while (uniqeAccountnumber(Ddusr.Username, "Users_Data.txt")) {
		cout << "Client with [" << Ddusr.Username << "] already exists, Enter another User Name: ";
		getline(cin >> ws, Ddusr.Username);
	}
	cout << "Enter Password? ";
	getline(cin >> ws, Ddusr.Password);
	return Ddusr;
}
string to_Binary(string decmal) {
	int decmall = stoi(decmal);

	string binn="", bina = "";
	if (decmall == 0) return "0";
	else if (decmall > 0) {
		while (decmall > 0) {
			bina += to_string(decmall % 2);
			decmall /= 2;
		}
	}
	for (int i = bina.length(); i >= 0; i--) {
		binn += bina[i];
	}

	return binn;


}
string to_decmall(string bin) {
	int D = 0;
	for (int i = 0; i < bin.length(); i++) {
		D +=( (int(bin[i])-48) * pow(2, i));
	}
	if (D == 127)
		D = -1;
	return to_string(D);
}
char messagePer(string val) {
	cout << endl;
	char Ans;
	cout << val;
	cin >> Ans;
	Ans = tolower(Ans);
	return (Ans=='y')?'1':'0';
}

string AllAccess() {
	string Access = "";
	Access += messagePer("Show Client List? y/n?");
	Access += messagePer("Add New Client y/n ? ");
	Access += messagePer("Delete Client? y/n?");
	Access += messagePer("update Client? y/n?");
	Access += messagePer("Find Client? y/n?");
	Access += messagePer("Transactions? y/n?");
	Access += messagePer("Manage Users? y/n?");
	return Access;
}
string  give_access() {
	
	char check;
	cout << "\nDO yau want to give full access? y/n ";
	cin >> check;
	check = tolower(check);
	if (check == 'y')
		return "-1";
	else {
	   
		cout << "\nyou want to give access to :\n";
		string Access = AllAccess();
		string Accesss=to_decmall(Access);
		return Accesss;
	}
	

}
string joinUser(User Ddusr) {
	string alldataa = "";
	alldataa += Ddusr.Username+"||";
	alldataa += Ddusr.Password+ "||";
	return alldataa;
}
void AddUsr(vector<string> Users) {
	User Ddusr;

	
	nl(50, '-');
	cout << "\n        Add New User Screen\n";
	nl(50, '-');
	cout << "Adding new User: \n";
	Ddusr = adduserdata();
	string Access=give_access();

	string alldataa = "";
	DataUsers.open("Users_Data.txt", ios::out | ios::app);
	if (DataUsers.is_open()) {
		
		alldataa = joinUser(Ddusr) + Access;
		DataUsers << alldataa << endl;
	}
}
void Delete_User(vector<string> Users) {
	string username;
	vector <string> usr;
	nl(50, 'x');
	cout << "\n           Delete Users Screen\n";
	nl(50, 'x');
	cout << "Please enter Username? ";
	getline(cin >> ws, username);
	for (string &user : Users) {
		usr=splitToVector(user);
		if (usr[0] == username) {
			cout << "The following are the client details: \n";
			nl(50, '-');
			cout << "Username     :" << usr[0] << endl;
			cout << "Password     :" << usr[1] << endl;
			cout << "Permissions  :" << usr[2] << endl;
			nl(50, '-');	
			char ans;
			cout << "Are you sure you want to delete this user? Y/N: ";
			cin >> ans;
			if (toupper(ans) == 'Y') {
				user = "";
				cout << "Deleting...........";
				Sleep(1000);
				cout << "\nUser with Username ==> " << username << " <== Deleted Successfully\n";
				ofstream DataUsers("Users_Data.txt", ios::out);
				for (string usr : Users) {
					if (usr!="")
						DataUsers << usr << endl;
				}
				cout << "\nPress any key to go back to Manage_Users...\n";
				system("pause>0");
				return;
			}
			else {
				cout << "\nPress any key to go back to Manage_Users...\n";
				system("pause>0");
				return;
			}
				
		}
	
	}
	cout << "\nUser With [" << usr[0] << "] is Not Found !...\n";
	system("pause>0");
	return;
}
void Update_User(vector<string>& Users) {
	string username;
	vector <string> usr;
	nl(50, 'x');
	cout << "\n           Update User Screen\n";
	nl(50, 'x');
	cout << "Please enter Username? ";
	getline(cin >> ws, username);
	for (string& user : Users) {
		usr = splitToVector(user);
		if (usr[0] == username) {
			cout << "The following are the client details: \n";
			nl(50, '-');
			cout << "Username     :" << usr[0] << endl;
			cout << "Password     :" << usr[1] << endl;
			cout << "Permissions  :" << usr[2] << endl;
			nl(50, '-');
			char ans;
			cout << "Are you sure you want to update this user? Y/N: ";
			cin >> ans;
			if (toupper(ans) == 'Y') {
				User upusr;
				upusr.Username = usr[0];
				cout << "Enter New Password? ";
				getline(cin >> ws, upusr.Password);
				string Access = give_access();
				user = joinUser(upusr) + Access;
				cout << "Updating...........";
				Sleep(1000);
				cout << "\nUser with Username ==> " << username << " <== Updated Successfully\n";
				ofstream DataUsers("Users_Data.txt", ios::out);
				for (string usr : Users) {
					if (usr != "")
						DataUsers << usr << endl;
				}
				cout << "\nPress any key to go back to Manage_Users...\n";
				system("pause>0");
				return;
			}
			else {
				cout << "\nPress any key to go back to Manage_Users...\n";
				system("pause>0");
				return;
			}
		}
	}
	cout << "\nUser With [" << usr[0] << "] is Not Found !...\n";
	system("pause>0");
	return;
}
void Find_User(vector<string>& Users) {
	nl(50, 'x');
	cout << "\n           Find User Screen\n";
	nl(50, 'x');
	string username;
	vector <string> usr;
	cout << "Please enter Username? ";
	getline(cin >> ws, username);
	for (string& user : Users) {
		usr = splitToVector(user);
		if (usr[0] == username) {
			cout << "The following are the client details: \n";
			nl(50, '-');
			cout << "Username     :" << usr[0] << endl;
			cout << "Password     :" << usr[1] << endl;
			cout << "Permissions  :" << usr[2] << endl;
			nl(50, '-');
			cout << "\nPress any key to go back to Manage_Users...\n";
			system("pause>0");
			return;
		}
	}
	cout << "\nUser With [" << usr[0] << "] is Not Found !...\n";
	system("pause>0");
	return;
}
	

void Manage_Users() {

	string input;
	int choose;



	while (true) {
		system("cls");
		vector<string> Users = fillVetor("Users_Data.txt");
		ScreenMngU();

		cin >> input;
		try {
			choose = stoi(input);
		}
		catch (...) {
			cout << "Invalid input! Please enter a number.\n";
			system("pause");
			continue; 
		}

		MngUser choice = static_cast<MngUser>(choose);

		system("cls");
		switch (choice) {

		case MngUser::Show:
			displayU(Users);
			break;

		case MngUser::Add: {
			char ch = 'y';
			while (tolower(ch) == 'y') {
				system("cls");
				AddUsr(Users);
				cout << "\nUser Added Successfully, Do you Want add More => Y/N <=: ";
				cin >> ch;
			}
			break;
		}

		case MngUser::Deletee:
			Delete_User(Users);
			break;

		case MngUser::Updatee: 
			Update_User(Users);
			break;
		case MngUser::Findd:
			Find_User(Users);
			break;

		case MngUser::Main_Menuee: {
			char c;
			cout << "Are You Sure Go to main menu (Y/N)...";
			cin >> c;
			c = toupper(c);
			if (c == 'Y')
				return;
			break;
		}

		default:
			cout << "\nEnter Valid Choice==> 1,2,....,7<==\nManage Users  ";
			system("pause>0");
		}
	}
}
int Find_Prem(vector<string>& Users, string username) {


	vector <string> usr;
	for (string& user : Users) {
		usr = splitToVector(user);
		if (usr[0] == username) {
			return stoi(usr[2]);
		}
	}

}
void Access_Denied() {
	nl(50, '=');
	cout << "Access Denied\n You dont Have Permission To this,\nPlease Conact Your Admin.\n";
	nl(50, '=');
	cout << "Press any key to go back to Main menu...";
	system("pause>0");
	return;
}
void choose(string Usernamee) {

	string input;
	int choose;

	while (true) {
		
		vector<string> Clyents = fillVetor("Clyents_Data.txt");
		vector<string> Users = fillVetor("Users_Data.txt");
		int prem=Find_Prem(Users, Usernamee);
		system("cls");
		screen();
		if (prem == -1) 
			prem = 127;
		cin >> input;

		try {
			choose = stoi(input);

		}
		catch (...) {
			cout << "Invalid input! Please enter a number.\n";
			system("pause");
			continue;
		}

		system("cls");

		if ((prem & choose )== 0&&choose!=10&&choose!=9) {
			Access_Denied();
			continue;
		}

		switch (choose) {

		case 1:
			display(Clyents);
			break;

		case 2: {
			char ans;
			do {
				system("cls");
				addClyent(Clyents);
				cout << "Adding...........";
				Sleep(1000);
				cout << "\nClient Added Successfully, Do you Want add More => Y/N <=: ";
				cin >> ans;
			} while (toupper(ans) == 'Y');

			cout << "\nMain Menu  ";
			system("pause");
			break;
		}
		case 3:
			Delete(Clyents);
			break;
		case 4:
			Update(Clyents);
			break;
		case 5:
			Find(Clyents);
			break;
		case 6:
			clear(Clyents);
			break;
		case 7:
			Transactions(Clyents);
			break;
        case 8:
            Manage_Users();
            break;
		case 9:
			login();
			break;
		case 10:
			cout << "Exiting....";
			Sleep(1000);
			system("cls");
			cout << "\n\n\n\n\n\n                    Thank You  =============== S A K R  =============== \n\n\n\n\n\n\n\n\n";
			return;

		default:
			cout << "\nEnter Valid Choice\nMain Menu   ";
			system("pause");
			return;

		}
	}
}
User EntertoManage() {
	User Usr;
	cout << "Enter Username? ";
	getline(cin >> ws, Usr.Username);
	cout << "Enter Password? ";
	getline(cin >> ws, Usr.Password);
	return Usr;
}

bool checkDataUser(User Usr) {
	string user;
	vector<string> USERS;

	DataUsers.open("Users_Data.txt", ios::in);
	if (DataUsers.is_open()) {
		while (getline(DataUsers, user)) {
			USERS = splitToVector(user);
			if (USERS[0] == Usr.Username && USERS[1] == Usr.Password) {
				DataUsers.close();
				return true;
			}
		}
		nl(40, '-');
		cout << "        Login Screen\n";
		nl(40, '-');
		cout << "Invlaid Usernarne/Password! \n";
		DataUsers.close();
		return false;
	}


	return false;
}

void login() {
	User Usr;
	nl(40, '-');
	cout << "        Login Screen\n";
	nl(40, '-');
	do {
		Usr = EntertoManage();
		system("cls");
	} while (!checkDataUser(Usr));
	
	choose(Usr.Username);
}

int main()
{

	login();

}