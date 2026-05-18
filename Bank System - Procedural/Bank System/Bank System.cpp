#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

struct stClient
{
	string AccountNumber;
	string PINCode;
	string Name;
	string Phone;
	double AccountBalance = 0;
	bool DeleteMark = false;
};

struct stUser
{
	string UserName;
	string Password;
	short Permissions;
	bool DeleteMark = false;
};

enum enTransactionMenuScreenChoices { Deposit = 1, WithDraw = 2, AllBalances = 3, GoToMainMenu = 4 };

enum enMainMenuScreenChoices { eClientsTable = 1, eFindClient = 2, eAddClient = 3, eUpdateClient = 4, eDeleteClient = 5, eTransaction = 6, eManageUsers = 7, eLogout = 8 };

enum enManageUsersMenuScreenChoices { eUsersList = 1, eFindUser = 2, eAddUser = 3, eUpdateUser = 4, eDeleteUser = 5, eMainMenu = 6 };

enum enPermissions { pAll = -1, pListClients = 1, pFindClient = 2, pAddNewClient = 4, pUpdateClient = 8, pDeleteClient = 16, pTransactions = 32, pManageUsers = 64 };

void MainMenuScreen();
void TransactionMenuScreen();
void ManageUsersScreen();
void Login();

const string Delim = "#//#";
const string ClientFileName = "Clients.txt";
const string UserFileName = "Users.txt";

stUser CurrentUser;

string GetWrongText(string Text)
{
	string WrongText = "\a\033[31m" + Text + "\033[0m";
	return WrongText;
}

string GetCorrectText(string Text)
{
	string CorrectText = "\033[32m" + Text + "\033[0m";
	return CorrectText;
}

vector <string> SplitString(string Line)
{
	vector <string> Words;
	string sWord = "";
	short Pos = 0;

	while ((Pos = Line.find(Delim)) != std::string::npos)
	{
		sWord = Line.substr(0, Pos);
		if (sWord != "")
		{
			Words.push_back(sWord);
		}

		Line.erase(0, Pos + Delim.length());
	}

	if (Line != "")
	{
		Words.push_back(Line);
	}
	return Words;
}

stClient ConvertLineToClient(string Line)
{
	vector <string> Words = SplitString(Line);
	stClient Client;

	Client.AccountNumber = Words[0];
	Client.PINCode = Words[1];
	Client.Name = Words[2];
	Client.Phone = Words[3];
	Client.AccountBalance = stod(Words[4]);

	return Client;
}

string ConvertClientToLine(stClient Client)
{
	string Line = "";

	Line += Client.AccountNumber + Delim;
	Line += Client.PINCode + Delim;
	Line += Client.Name + Delim;
	Line += Client.Phone + Delim;
	Line += to_string(Client.AccountBalance);

	return Line;
}

bool IsClientExistByAccountNumber(string AccountNumber)
{
	fstream File;
	File.open(ClientFileName, ios::in);

	string Line = "";
	stClient Client;
	if (File.is_open())
	{
		while (getline(File, Line))
		{
			Client = ConvertLineToClient(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				return true;
			}
		}
		File.close();
	}
	else
	{
		cout << GetWrongText("\nCan't Open Clients File :-(") << endl;
	}
	return false;
}

stClient ReadNewClient()
{
	stClient Client;

	cout << "\033[92m--------------------" << endl;
	cout << "   Add New Client   " << endl;
	cout << "--------------------\033[0m" << endl;

	cout << "Enter Account Numebr : ";
	getline(cin >> ws, Client.AccountNumber);

	while (IsClientExistByAccountNumber(Client.AccountNumber))
	{
		cout << GetWrongText("\nAccount Number Is Already Exist");
		cout << "\nEnter Account Number: ";
		getline(cin, Client.AccountNumber);
	}

	cout << "Enter PIN Code       : ";
	getline(cin, Client.PINCode);

	cout << "Enter Name           : ";
	getline(cin, Client.Name);

	cout << "Enter Phone          : ";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance: ";
	cin >> Client.AccountBalance;

	return Client;
}

vector <stClient> LoadClientsFromFile()
{
	vector <stClient> Clients;
	fstream File;
	File.open(ClientFileName, ios::in);

	string Line = "";
	stClient Client;

	if (File.is_open())
	{
		while (getline(File, Line))
		{
			Client = ConvertLineToClient(Line);
			Clients.push_back(Client);
		}
		File.close();
	}
	else
	{
		cout << GetWrongText("\nCan't Open Clients File :-(\n") << endl;
	}
	return Clients;
}

void AddDataLineToFile(string Line)
{
	fstream File;
	File.open(ClientFileName, ios::app | ios::out);

	if (File.is_open())
	{
		File << Line << endl;

		File.close();
	}
	else
	{
		cout << GetWrongText("\nCan't Open Clients File :-(") << endl;
	}
}

void AddNewClient()
{
	stClient Client = ReadNewClient();
	string Line = ConvertClientToLine(Client);

	AddDataLineToFile(Line);
}

void AddClients()
{
	char AddCheck = 'Y';

	while (toupper(AddCheck) == 'Y')
	{
		system("cls");

		AddNewClient();

		cout << GetCorrectText("\nClient Added Successfult, Do You Want To Add More Clients? (Y/N): ");
		cin >> AddCheck;
	}
}

// ------------------------------------------------------------------------ //

string ConvertUserToLine(stUser User)
{
	string Line = "";

	Line += User.UserName + Delim;
	Line += User.Password + Delim;
	Line += to_string(User.Permissions);

	return Line;
}

void AddUserLineToFile(string Line)
{
	fstream File;
	File.open(UserFileName, ios::app | ios::out);

	if (File.is_open())
	{
		File << Line << endl;

		File.close();
	}
	else
	{
		cout << GetWrongText("\nCan't Open Users File :-(") << endl;
	}
}

stUser ConvertLineToUser(string Line)
{
	stUser User;
	vector <string> UserWords = SplitString(Line);

	User.UserName = UserWords[0];
	User.Password = UserWords[1];
	User.Permissions = stoi(UserWords[2]);

	return User;
}

vector <stUser> LoadUsersFromFile()
{
	vector <stUser> Users;

	string Line = "";
	stUser User;

	fstream File;
	File.open(UserFileName, ios::in);

	if (File.is_open())
	{
		while (getline(File, Line))
		{
			User = ConvertLineToUser(Line);
			if (!User.DeleteMark)
			{
				Users.push_back(User);
			}
		}
		File.close();
	}
	else
	{
		cout << GetWrongText("\nCan't Open Users File :-(\n") << endl;
	}
	return Users;
}

bool IsUserExistByUserName(string UserName)
{
	string Line = "";
	stUser User;

	fstream File;
	File.open(UserFileName, ios::in);

	if (File.is_open())
	{
		while (getline(File, Line))
		{
			User = ConvertLineToUser(Line);
			if (User.UserName == UserName)
			{
				return true;
			}
		}
	}
	else
	{
		cout << GetWrongText("\nCan't Open Users File :-(") << endl;
	}
	return false;
}

short AskForPermissions()
{
	int PermissionNumber = 0;
	char CheckAccess = 'Y';

	cout << "\nDo You Want Give User Full Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		return -1;
	}

	cout << "Do You Want Give User Clients List Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		PermissionNumber += enPermissions::pListClients;
	}

	cout << "Do You Want Give User Find Client Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		PermissionNumber += enPermissions::pFindClient;
	}

	cout << "Do You Want Give User Add Client Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		PermissionNumber += enPermissions::pAddNewClient;
	}

	cout << "Do You Want Give User Update Client Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		PermissionNumber += enPermissions::pUpdateClient;
	}

	cout << "Do You Want Give User Delete Client Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		PermissionNumber += enPermissions::pDeleteClient;
	}

	cout << "Do You Want Give User Transaction Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		PermissionNumber += enPermissions::pTransactions;
	}

	cout << "Do You Want Give User Manage Users Access? ";
	cin >> CheckAccess;
	if (toupper(CheckAccess) == 'Y')
	{
		PermissionNumber += enPermissions::pManageUsers;
	}

	if (PermissionNumber == 127)
	{
		return -1;
	}
	return PermissionNumber;
}

stUser ReadNewUser()
{
	stUser User;

	cout << "Enter User Name: ";
	getline(cin >> ws, User.UserName);

	while (IsUserExistByUserName(User.UserName))
	{
		cout << GetWrongText("User Name Already Exist");
		cout << "Enter User Name: ";
		getline(cin, User.UserName);
	}

	cout << "Enter User Password: ";
	getline(cin, User.Password);

	User.Permissions = AskForPermissions();

	return User;
}

void AddNewUser()
{
	stUser User = ReadNewUser();
	string Line = ConvertUserToLine(User);
	AddUserLineToFile(Line);
	vector <stUser> Users = LoadUsersFromFile();
}

void AddUsers()
{
	char Check = 'Y';

	while (toupper(Check) == 'Y')
	{

		AddNewUser();

		cout << GetCorrectText("\nUser Added Successfuly, Do You Want To Add More? (Y/N): ");
		cin >> Check;
	}
}

void PrintListUsersHeader()
{
	cout << left;
	cout << "--------------------------------------------------------------------------------------------------------------" << endl;
	cout << "\033[96m| " << setw(28) << "User Name";
	cout << "| " << setw(48) << "Password";
	cout << "| " << setw(28) << "Permission\033[0m";
	cout << "\n______________________________________________________________________________________________________________\n" << endl;
}

void PrintListUsers(vector <stUser>& Users)
{
	cout << "\n\n\t\t\t\t\t        Users List " << Users.size() << " Client(s)\n" << endl;

	PrintListUsersHeader();

	for (stUser User : Users)
	{
		if (!User.DeleteMark)
		{
			cout << left;
			cout << "| " << setw(28) << User.UserName;
			cout << "| " << setw(48) << User.Password;
			cout << "| " << setw(28) << User.Permissions;
			cout << endl;
		}
	}

	cout << "\n______________________________________________________________________________________________________________" << endl;
}

string ReadUserName()
{
	string UserName = "";

	cout << "\nEnter User Name: ";
	getline(cin >> ws, UserName);

	return UserName;
}

void PrintUserCard(stUser User)
{
	cout << "\n\t\tUser Details" << endl;
	cout << "\033[90m-------------------------------------" << endl;
	cout << "User Name   : " << User.UserName << endl;
	cout << "Password    : " << User.Password << endl;
	cout << "Permissions : " << User.Permissions << endl;
	cout << "_____________________________________\033[0m" << endl;
}

bool FindUserByUserName(string UserName, vector <stUser> Users, stUser& User)
{
	for (stUser U : Users)
	{
		if (U.UserName == UserName)
		{
			User = U;
			return true;
		}
	}
	return false;
}

void FindUser(vector <stUser>& Users)
{
	string UserName = ReadUserName();
	stUser User;

	while (!FindUserByUserName(UserName, Users, User))
	{
		cout << GetWrongText("\n\nUser Name [" + UserName + "] Doesn't Exist") << endl;
		UserName = ReadUserName();
	}

	cout << '\n';
	PrintUserCard(User);

}

vector <stUser> SaveUsersFile(vector <stUser>& Users)
{
	fstream File;
	File.open(UserFileName, ios::out);

	string Line = "";

	if (File.is_open())
	{
		for (stUser User : Users)
		{
			Line = ConvertUserToLine(User);
			if (!User.DeleteMark)
			{
				File << Line << endl;
			}
		}
		File.close();
	}
	else
	{
		cout << GetWrongText("\nCan't Open File :-(") << endl;
	}
	return Users;
}

stUser UpdateUserInfo()
{
	stUser User;

	cout << "Enter User Name: ";
	getline(cin >> ws, User.UserName);

	while (IsUserExistByUserName(User.UserName))
	{
		cout << GetWrongText("\nUser Name Is Already Exist") << endl;

		cout << "Enter User Name: ";
		getline(cin, User.UserName);
	}

	cout << "Enter Password: ";
	getline(cin, User.Password);

	short Permissions = AskForPermissions();
	User.Permissions = Permissions;

	return User;
}

bool UpdateUser(vector <stUser>& Users)
{
	string UserName = ReadUserName();
	stUser User;
	char UpdateCheck = 'Y';

	while (!FindUserByUserName(UserName, Users, User))
	{
		cout << GetWrongText("\n\nUser With User Name [" + UserName + "] Dosen't Exist") << endl;
		UserName = ReadUserName();
	}

	PrintUserCard(User);

	cout << "Are You Sure To Update This User? (Y/N) ";
	cin >> UpdateCheck;

	if (toupper(UpdateCheck) == 'Y')
	{
		for (stUser& U : Users)
		{
			if (U.UserName == UserName)
			{
				U = UpdateUserInfo();
				break;
			}
		}
		SaveUsersFile(Users);
		Users = LoadUsersFromFile();

		cout << GetCorrectText("\nClient Added Successfuly :-)") << endl;
		return true;
	}

	return false;
}

bool MarkUserByUserNameToDelete(string UserName, vector <stUser>& Users)
{
	for (stUser& User : Users)
	{
		if (User.UserName == UserName)
		{
			User.DeleteMark = true;
			return true;
		}
	}
	return false;
}

bool DeleteUser(vector <stUser>& Users)
{
	string UserName = ReadUserName();
	stUser User;
	char DeleteCheck = 'Y';

	while (!FindUserByUserName(UserName, Users, User))
	{
		cout << GetWrongText("User With User Name [" + UserName + "] Not Found :-(") << endl;
		UserName = ReadUserName();
	}


	PrintUserCard(User);

	cout << "\nAre You Sure To Delete This User? (Y/N) ";
	cin >> DeleteCheck;

	if (toupper(DeleteCheck) == 'Y')
	{
		if (UserName == "Admin")
		{
			cout << GetWrongText("\nYou Cannot Delete Admin!!\n") << endl;
			return false;
		}

		MarkUserByUserNameToDelete(UserName, Users);

		SaveUsersFile(Users);
		Users = LoadUsersFromFile();

		cout << GetCorrectText("\nClient Deleted Successfuly :-)\n") << endl;
		return true;
	}

	return false;
}

void ListUsersScreen()
{
	system("cls");

	vector <stUser> Users = LoadUsersFromFile();

	cout << "\t\t\t\t\t\033[92m    -----------------------------" << endl;
	cout << "\t\t\t\t\t         List Users Screen    " << endl;
	cout << "\t\t\t\t\t    _____________________________\033[0m\n" << endl;

	PrintListUsers(Users);
	Users = LoadUsersFromFile();
}

void FindUserScreen()
{
	system("cls");

	vector <stUser> Users = LoadUsersFromFile();

	cout << "\033[92m--------------------" << endl;
	cout << "  Find User Screen  " << endl;
	cout << "____________________\033[0m" << endl;

	FindUser(Users);
}

void AddUsersScreen()
{
	system("cls");

	vector <stUser> Users = LoadUsersFromFile();

	cout << "\033[92m-------------------" << endl;
	cout << "  Add User Screen  " << endl;
	cout << "___________________\033[0m" << endl;

	AddUsers();
	Users = LoadUsersFromFile();
}

void UpdateUserScreen()
{
	system("cls");

	vector <stUser> Users = LoadUsersFromFile();

	cout << "\033[92m----------------------" << endl;
	cout << "  Update User Screen  " << endl;
	cout << "______________________\033[0m" << endl;

	UpdateUser(Users);
	Users = LoadUsersFromFile();
}

void DeleteUserScreen()
{
	system("cls");

	vector <stUser> Users = LoadUsersFromFile();

	cout << "\033[92m----------------------" << endl;
	cout << "  Delete User Screen  " << endl;
	cout << "______________________\033[0m" << endl;

	DeleteUser(Users);
	Users = LoadUsersFromFile();
}

bool CheckAccess(enPermissions Permission)
{
	if (Permission == enPermissions::pAll)
	{
		return true;
	}
	if ((Permission & CurrentUser.Permissions) == Permission)
	{
		return true;
	}
	return false;
}

void NotAccessMessage()
{
	cout << "--------------------------------" << endl;
	cout << "Access Denied," << endl;
	cout << "You Don't Have Access To This" << endl;
	cout << "You Can Contact With Admin" << endl;
	cout << "________________________________" << endl;

	cout << "\n\nPress Any Key To Go Back To Main Menu Screen...";
	system("pause>0");
	MainMenuScreen();
}

void GoBackToManageUsersScreen()
{
	cout << "\nPress Any Key To Go Back To Manage Users Screen..." << endl;
	system("pause>0");
	ManageUsersScreen();

}

enManageUsersMenuScreenChoices ReadManageUsersChoice()
{
	short Choice = 0;

	cout << "Enter Your Choice: ";
	cin >> Choice;

	while (cin.fail() || Choice < 1 || Choice > 6)
	{
		cout << GetWrongText("\nInvalid Choice") << endl;

		cout << "Enter Your Choice: ";
		cin >> Choice;
	}
	return (enManageUsersMenuScreenChoices)Choice;
}

void PerformManageUsersChoice(enManageUsersMenuScreenChoices ManageUsersChoice)
{
	switch (ManageUsersChoice)
	{
	case enManageUsersMenuScreenChoices::eUsersList:
		ListUsersScreen();
		GoBackToManageUsersScreen();
		break;

	case enManageUsersMenuScreenChoices::eFindUser:
		FindUserScreen();
		GoBackToManageUsersScreen();
		break;

	case enManageUsersMenuScreenChoices::eAddUser:
		AddUsersScreen();
		GoBackToManageUsersScreen();
		break;

	case enManageUsersMenuScreenChoices::eUpdateUser:
		UpdateUserScreen();
		GoBackToManageUsersScreen();
		break;

	case enManageUsersMenuScreenChoices::eDeleteUser:
		DeleteUserScreen();
		GoBackToManageUsersScreen();
		break;

	case enManageUsersMenuScreenChoices::eMainMenu:
		MainMenuScreen();
		return;
	}
}

void ManageUsersScreen()
{
	if (!CheckAccess(enPermissions::pManageUsers))
	{
		NotAccessMessage();
		return;
	}

	system("cls");

	cout << "=========================" << endl;
	cout << "   Manage Users Screen   " << endl;
	cout << "=========================" << endl;
	cout << "   [1]  Users List" << endl;
	cout << "   [2]  Find User" << endl;
	cout << "   [3]  Add User" << endl;
	cout << "   [4]  Update User" << endl;
	cout << "   [5]  Delete User" << endl;
	cout << "   [6]  Main Menu" << endl;
	cout << "=========================" << endl;

	enManageUsersMenuScreenChoices ManageUsersChoice = ReadManageUsersChoice();
	PerformManageUsersChoice(ManageUsersChoice);
}

// ------------------------------------------------------------------------ //

void PrintTableHeader()
{
	cout << left;
	cout << "------------------------------------------------------------------------------------------------------------------------" << endl;
	cout << "\033[96m| " << setw(18) << "Account Number";
	cout << "| " << setw(18) << "PIN Code";
	cout << "| " << setw(38) << "Name";
	cout << "| " << setw(18) << "Phone";
	cout << "| " << setw(18) << "Account Balance\033[0m";
	cout << "\n________________________________________________________________________________________________________________________\n" << endl;
}

void PrintTable(vector <stClient> Clients)
{
	cout << "\n\n\t\t\t\t\t\tShow " << Clients.size() << " Client(s) Data\n" << endl;
	PrintTableHeader();

	for (stClient Client : Clients)
	{
		if (!Client.DeleteMark)
		{
			cout << left;
			cout << "| " << setw(18) << Client.AccountNumber;
			cout << "| " << setw(18) << Client.PINCode;
			cout << "| " << setw(38) << Client.Name;
			cout << "| " << setw(18) << Client.Phone;
			cout << "| " << setw(18) << Client.AccountBalance;
			cout << endl;
		}
	}
	cout << "\n________________________________________________________________________________________________________________________" << endl;
}

string ReadAccountNumber()
{
	string AccountNumber = "";

	cout << "Enter Account Number: ";
	getline(cin >> ws, AccountNumber);

	return AccountNumber;
}

bool FindClientByAccountNumber(string AccountNumber, vector <stClient> Clients, stClient& Client)
{
	for (stClient C : Clients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;
}

void PrintClientCard(stClient Client)
{
	cout << "\n\t\tClient Details" << endl;
	cout << "\033[90m---------------------------------------------------" << endl;
	cout << "Account Number : " << Client.AccountNumber << endl;
	cout << "PIN Code       : " << Client.PINCode << endl;
	cout << "Name           : " << Client.Name << endl;
	cout << "Phone          : " << Client.Phone << endl;
	cout << "Account Balance: " << Client.AccountBalance << endl;
	cout << "___________________________________________________\033[0m" << endl;
}

bool FindClient(vector <stClient> Clients)
{
	string AccountNumber = ReadAccountNumber();
	stClient Client;

	if (FindClientByAccountNumber(AccountNumber, Clients, Client))
	{
		PrintClientCard(Client);
		return true;
	}
	else
	{
		cout << GetWrongText("\nClient With Account Number (" + AccountNumber + ") Cannot Found\n") << endl;
		return false;
	}
}

bool MarkClientToDelete(string AccountNumber, vector <stClient>& Clients)
{
	for (stClient& C : Clients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.DeleteMark = true;
			return true;
		}
	}
	return false;
}

vector <stClient> SaveUpdatedFile(vector <stClient> Clients)
{
	fstream File;
	File.open(ClientFileName, ios::out);

	string Line = "";
	if (File.is_open())
	{
		for (stClient C : Clients)
		{
			if (!C.DeleteMark)
			{
				Line = ConvertClientToLine(C);
				File << Line << endl;
			}
		}
		File.close();
	}
	else
	{
		cout << GetWrongText("\nCan't Open File :-(\n") << endl;
	}
	return Clients;
}

bool DeleteClient(vector <stClient>& Clients)
{
	string AccountNumber = ReadAccountNumber();
	stClient Client;
	char DeleteCheck = 'Y';

	if (FindClientByAccountNumber(AccountNumber, Clients, Client))
	{
		PrintClientCard(Client);

		cout << "\nAre You Sure To Delete This Client? (Y/N) ";
		cin >> DeleteCheck;

		if (toupper(DeleteCheck) == 'Y')
		{
			MarkClientToDelete(Client.AccountNumber, Clients);
			SaveUpdatedFile(Clients);

			cout << GetCorrectText("\nClient Deleted Successfuly :-)\n") << endl;
			return true;
		}
		return false;

	}
	else
	{
		cout << GetWrongText("\nClient With Account Number (" + AccountNumber + ") Cannot Found :-(\n") << endl;
	}
	return false;
}

stClient RewriteClientInfo(string AccountNumber)
{
	stClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "Enter PIN Code       : ";
	getline(cin >> ws, Client.PINCode);

	cout << "Enter Name           : ";
	getline(cin, Client.Name);

	cout << "Enter Phone          : ";
	getline(cin, Client.Phone);

	cout << "Enter Account Balance: ";
	cin >> Client.AccountBalance;

	return Client;
}

bool UpdateClientByAccountNumber(vector <stClient>& Clients)
{
	string AccountNumber = ReadAccountNumber();
	stClient Client;
	char UpdateCheck = 'Y';

	if (FindClientByAccountNumber(AccountNumber, Clients, Client))
	{
		PrintClientCard(Client);

		cout << "\nAre You Sure To Update This Client? (Y/N) ";
		cin >> UpdateCheck;

		if (toupper(UpdateCheck) == 'Y')
		{
			for (stClient& C : Clients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = RewriteClientInfo(AccountNumber);
					break;
				}
			}
			SaveUpdatedFile(Clients);

			cout << GetCorrectText("\nClient Updated Successfuly\n") << endl;
			return true;
		}

	}
	else
	{
		cout << GetWrongText("\nClient With Account Number (" + AccountNumber + ") Cannot Found :-(\n") << endl;
		return false;
	}
}

void ClientsTableScreen()
{
	if (!CheckAccess(enPermissions::pListClients))
	{
		NotAccessMessage();
		return;
	}

	system("cls");

	vector <stClient> Clients = LoadClientsFromFile();

	cout << "\t\t\t\t\t\033[92m    -----------------------------" << endl;
	cout << "\t\t\t\t\t         Clients Table Screen    " << endl;
	cout << "\t\t\t\t\t    _____________________________\033[0m\n" << endl;

	PrintTable(Clients);
}

void FindClientScreen()
{
	if (!CheckAccess(enPermissions::pFindClient))
	{
		NotAccessMessage();
		return;
	}

	system("cls");

	vector <stClient> Clients = LoadClientsFromFile();

	cout << "\033[92m----------------------------" << endl;
	cout << "     Find Client Screen     " << endl;
	cout << "____________________________\033[0m\n" << endl;

	FindClient(Clients);
}

void AddClientsScreen()
{
	if (!CheckAccess(enPermissions::pAddNewClient))
	{
		NotAccessMessage();
		return;
	}

	system("cls");

	vector <stClient> Clients = LoadClientsFromFile();

	cout << "\033[92m----------------------------" << endl;
	cout << "     Add Clients Screen     " << endl;
	cout << "____________________________\033[0m\n" << endl;

	AddClients();
	Clients = LoadClientsFromFile();
}

void UpdateClientScreen()
{
	if (!CheckAccess(enPermissions::pUpdateClient))
	{
		NotAccessMessage();
		return;
	}

	system("cls");

	vector <stClient> Clients = LoadClientsFromFile();

	cout << "\033[92m------------------------------" << endl;
	cout << "     Update Client Screen     " << endl;
	cout << "______________________________\033[0m\n" << endl;

	UpdateClientByAccountNumber(Clients);
}

void DeleteClientScreen()
{
	if (!CheckAccess(enPermissions::pDeleteClient))
	{
		NotAccessMessage();
		return;
	}

	system("cls");

	vector <stClient> Clients = LoadClientsFromFile();

	cout << "\033[92m------------------------------" << endl;
	cout << "     Delete Client Screen     " << endl;
	cout << "______________________________\033[0m" << endl;

	DeleteClient(Clients);
}

void EndScreen()
{
	system("cls");

	Login();
}

void ChangeAmount(string AccountNumber, double Amount, vector <stClient>& Clients)
{
	for (stClient& Client : Clients)
	{
		if (Client.AccountNumber == AccountNumber)
		{
			Client.AccountBalance += Amount;
			break;
		}
	}
}

void DepositScreen()
{
	system("cls");

	cout << "\033[92m----------------------------" << endl;
	cout << "       Deposit Screen       " << endl;
	cout << "____________________________\033[0m\n" << endl;


	string AccountNumber = ReadAccountNumber();
	vector <stClient> Clients = LoadClientsFromFile();
	stClient Client;

	double DepositAmount = 0;
	char DepositCheck = 'Y';


	while (!FindClientByAccountNumber(AccountNumber, Clients, Client))
	{
		cout << GetWrongText("Can't Find This Client :-(\n") << endl;
		AccountNumber = ReadAccountNumber();
	}

	PrintClientCard(Client);

	cout << "\nEnter Deposit Amount: ";
	cin >> DepositAmount;

	cout << "\nAre You Sure To Deposit This Amount? (Y/N) ";
	cin >> DepositCheck;

	if (toupper(DepositCheck) == 'Y')
	{
		ChangeAmount(Client.AccountNumber, DepositAmount, Clients);
		SaveUpdatedFile(Clients);
		Clients = LoadClientsFromFile();

		cout << GetCorrectText("\n\nTransaction Done Successfuly :-)\n") << endl;
	}
}

void WithDrawScreen()
{
	system("cls");

	cout << "\033[92m----------------------------" << endl;
	cout << "       WithDraw Screen      " << endl;
	cout << "____________________________\033[0m\n" << endl;

	vector <stClient> Clients = LoadClientsFromFile();
	string AccountNumber = ReadAccountNumber();
	stClient Client;

	double WithDrawAmount = 0;
	char WithDrawCheck = 'Y';

	while (!FindClientByAccountNumber(AccountNumber, Clients, Client))
	{
		cout << GetWrongText("\nCan't Find This Client :-(\n") << endl;
		AccountNumber = ReadAccountNumber();
	}
	PrintClientCard(Client);

	cout << "\nEnter WithDraw Amount: ";
	cin >> WithDrawAmount;

	while (WithDrawAmount > Client.AccountBalance)
	{
		cout << GetWrongText("\nThis Over Your Limit, You Can WithDraw Up To: " + to_string(Client.AccountBalance)) << endl;
		cout << "\nEnter WithDraw Amount: ";
		cin >> WithDrawAmount;
	}

	cout << "\nAre You Sure To WithDraw In This Client? (Y/N) ";
	cin >> WithDrawCheck;

	if (toupper(WithDrawCheck) == 'Y')
	{
		ChangeAmount(Client.AccountNumber, -WithDrawAmount, Clients);
		SaveUpdatedFile(Clients);
		Clients = LoadClientsFromFile();

		cout << GetCorrectText("\nTransaction Done Successfuly :-)") << endl;
	}

}

void AllBalancesHeader()
{
	cout << left;
	cout << "\n------------------------------------------------------------------------------------------------------------------------" << endl;
	cout << "\033[96m| " << setw(28) << "Account Number";
	cout << "| " << setw(58) << "Name";
	cout << "| " << setw(28) << "Balance\033[0m";
	cout << "\n________________________________________________________________________________________________________________________\n" << endl;
}

void AllBalancesScreen()
{
	system("cls");

	vector <stClient> Clients = LoadClientsFromFile();

	cout << "\t\t\t\t\t\033[92m    -----------------------------" << endl;
	cout << "\t\t\t\t\t         All Balances Screen    " << endl;
	cout << "\t\t\t\t\t    _____________________________\033[0m\n" << endl;

	cout << "\n\n\t\t\t\t\t      Balances List " << Clients.size() << " Client(s)\n" << endl;

	AllBalancesHeader();

	for (stClient Client : Clients)
	{
		cout << left;
		cout << "| " << setw(28) << Client.AccountNumber;
		cout << "| " << setw(58) << Client.Name;
		cout << "| " << setw(28) << Client.AccountBalance;
		cout << endl;
	}

	cout << "\n________________________________________________________________________________________________________________________" << endl;
}

void GoBackToTransactionMenu()
{
	cout << "\n\nPress Any Key To Go Transaction Menu Back...";
	system("Pause>0");
	TransactionMenuScreen();
}

enTransactionMenuScreenChoices ReadTransactionMenuChoice()
{
	short TransactionChoice = 0;

	cout << "Enter Your Choice: (1 - 4) ";
	cin >> TransactionChoice;

	while (cin.fail() || TransactionChoice < 1 || TransactionChoice > 4)
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		cout << GetWrongText("\nInvalid Choice, Try Again: ");
		cin >> TransactionChoice;
	}
	return (enTransactionMenuScreenChoices)TransactionChoice;
}

void PerformTransactionMenuChoice(enTransactionMenuScreenChoices TransactionChoice)
{
	system("cls");

	switch (TransactionChoice)
	{
	case enTransactionMenuScreenChoices::Deposit:
		DepositScreen();
		GoBackToTransactionMenu();
		break;

	case enTransactionMenuScreenChoices::WithDraw:
		WithDrawScreen();
		GoBackToTransactionMenu();
		break;

	case enTransactionMenuScreenChoices::AllBalances:
		AllBalancesScreen();
		GoBackToTransactionMenu();
		break;

	case enTransactionMenuScreenChoices::GoToMainMenu:
		MainMenuScreen();
		break;

	}
}

void TransactionMenuScreen()
{
	if (!CheckAccess(enPermissions::pTransactions))
	{
		NotAccessMessage();
		return;
	}

	system("cls");

	cout << "================================" << endl;
	cout << "  Transaction Menu Bank Screen  " << endl;
	cout << "================================" << endl;
	cout << "   [1]  Deposit" << endl;
	cout << "   [2]  WithDraw" << endl;
	cout << "   [3]  All Balances" << endl;
	cout << "   [4]  Go Back To Main Menu" << endl;
	cout << "================================\n" << endl;

	enTransactionMenuScreenChoices TransactionChoice = ReadTransactionMenuChoice();
	PerformTransactionMenuChoice(TransactionChoice);
}

// ------------------------------------------------------------------------ //

void GoBackToMainMenu()
{
	cout << "\n\nPress Any Key To Go Main Menu Back...";
	system("pause>0");
	MainMenuScreen();
}

enMainMenuScreenChoices ReadMainMenuChoice()
{
	short Choice = 0;

	cout << "Enter Your Choice (1 - 8) ";
	cin >> Choice;

	while (cin.fail() || Choice < 1 || Choice > 8)
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		cout << "Invalid Choice, Try Again: ";
		cin >> Choice;
	}
	return (enMainMenuScreenChoices)Choice;
}

void PerformMainMenuChoice(enMainMenuScreenChoices ReadChoice)
{
	while (true)
	{
		system("cls");

		switch (ReadChoice)
		{
		case enMainMenuScreenChoices::eClientsTable:
			ClientsTableScreen();
			GoBackToMainMenu();
			break;

		case enMainMenuScreenChoices::eFindClient:
			FindClientScreen();
			GoBackToMainMenu();
			break;

		case enMainMenuScreenChoices::eAddClient:
			AddClientsScreen();
			GoBackToMainMenu();
			break;

		case enMainMenuScreenChoices::eUpdateClient:
			UpdateClientScreen();
			GoBackToMainMenu();
			break;

		case enMainMenuScreenChoices::eDeleteClient:
			DeleteClientScreen();
			GoBackToMainMenu();
			break;

		case enMainMenuScreenChoices::eTransaction:
			TransactionMenuScreen();
			break;

		case enMainMenuScreenChoices::eManageUsers:
			ManageUsersScreen();
			break;

		case enMainMenuScreenChoices::eLogout:
			EndScreen();
			break;
		}
	}
}

void MainMenuScreen()
{
	system("cls");

	cout << "=============================" << endl;
	cout << "    Main Menu Bank Screen    " << endl;
	cout << "=============================" << endl;
	cout << "   [1]  Show Clients Table" << endl;
	cout << "   [2]  Find Client" << endl;
	cout << "   [3]  Add Client" << endl;
	cout << "   [4]  Update Client" << endl;
	cout << "   [5]  Delete Client" << endl;
	cout << "   [6]  Transaction Menu" << endl;
	cout << "   [7]  Manage Users" << endl;
	cout << "   [8]  Logout" << endl;
	cout << "=============================\n" << endl;

	enMainMenuScreenChoices Choice = ReadMainMenuChoice();
	PerformMainMenuChoice(Choice);
}

bool FindUserByUserNameAndPassword(string UserName, string Password, stUser& User)
{
	vector <stUser> Users = LoadUsersFromFile();
	stUser U;

	if (FindUserByUserName(UserName, Users, U))
	{
		if (U.Password == Password)
		{
			User = U;
			return true;
		}
	}
	return false;
}

bool LoadUserInfo(string UserName, string Password)
{
	if (FindUserByUserNameAndPassword(UserName, Password, CurrentUser))
	{
		return true;
	}
	return false;
}

void Login()
{
	stUser User;
	bool LoginIsFaild = false;

	do
	{
		system("cls");

		cout << "\033[92m------------------" << endl;
		cout << "   Login Screen   " << endl;
		cout << "__________________\033[0m" << endl;

		if (LoginIsFaild)
		{
			cout << GetWrongText("\nInvalid (UserName/Password)") << endl;
		}

		cout << "\nUser Name: ";
		cin >> User.UserName;

		cout << "Password: ";
		cin >> User.Password;

		LoginIsFaild = !LoadUserInfo(User.UserName, User.Password);
	} while (LoginIsFaild);

	MainMenuScreen();
}

void StartBankSystem()
{
	Login();
}

int main()
{
	StartBankSystem();

	return 0;
}